// Several threads use one new font face at the same moment, as NinjaTrader's windows do. The font loader hands out
// a separate copy for every read, as WPF's own loader can. Ends with "CMAP PASS"; without the dwrite fix it crashes or
// finds wrong glyphs. Usage: cmap.exe <font.ttf> [rounds]
#include <windows.h>
#include <dwrite.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static BYTE *file; static DWORD size; static volatile LONG parts; // parts: font pieces handed out and not given back
struct Stream : IDWriteFontFileStream { LONG ref = 1;
    HRESULT WINAPI QueryInterface(REFIID, void **o) { *o = this; AddRef(); return S_OK; }
    ULONG WINAPI AddRef() { return InterlockedIncrement(&ref); }
    ULONG WINAPI Release() { ULONG r = InterlockedDecrement(&ref); if (!r) delete this; return r; }
    HRESULT WINAPI ReadFileFragment(const void **p, UINT64 off, UINT64 n, void **ctx) {
        *ctx = 0; *p = 0; if (off > size || n > size - off) return E_FAIL;
        void *c = malloc(n + 1); memcpy(c, file + off, n); InterlockedIncrement(&parts); *p = *ctx = c; return S_OK; }
    void WINAPI ReleaseFileFragment(void *ctx) { if (ctx) InterlockedDecrement(&parts); free(ctx); }
    HRESULT WINAPI GetFileSize(UINT64 *n) { *n = size; return S_OK; }
    HRESULT WINAPI GetLastWriteTime(UINT64 *t) { *t = 0; return S_OK; } };
struct Loader : IDWriteFontFileLoader {
    HRESULT WINAPI QueryInterface(REFIID, void **o) { *o = this; return S_OK; }
    ULONG WINAPI AddRef() { return 2; }
    ULONG WINAPI Release() { return 1; }
    HRESULT WINAPI CreateStreamFromKey(const void *, UINT32, IDWriteFontFileStream **s) { *s = new Stream; return S_OK; } } loader;
enum { N = 6, CHARS = 90 };
static IDWriteTextAnalyzer *an; static WCHAR text[CHARS + 1];
static IDWriteFontFace *face; static UINT16 want[CHARS]; static UINT32 chars[CHARS]; static HANDLE go[N], done[N]; static volatile LONG spin, wrong; static bool quit;
static bool shape() { DWRITE_SCRIPT_ANALYSIS sa = {}; UINT16 cl[CHARS], g[CHARS * 2]; DWRITE_SHAPING_TEXT_PROPERTIES tp[CHARS]; DWRITE_SHAPING_GLYPH_PROPERTIES gp[CHARS * 2]; UINT32 n = 0;
    HRESULT hr = an->GetGlyphs(text, CHARS, face, FALSE, FALSE, &sa, L"en-us", 0, 0, 0, 0, CHARS * 2, cl, tp, g, gp, &n); return hr == S_OK && n == CHARS && !memcmp(g, want, sizeof want); }
static DWORD WINAPI worker(void *a) { int i = (int)(INT_PTR)a; for (;;) { WaitForSingleObject(go[i], INFINITE); if (quit) return 0;
    InterlockedIncrement(&spin); while (spin < N) ;
    UINT16 g[CHARS]; for (int k = 0; k < 4; k++) { face->GetGlyphIndices(chars, CHARS, g); if (memcmp(g, want, sizeof g)) InterlockedIncrement(&wrong); if (!shape()) InterlockedIncrement(&wrong); }
    SetEvent(done[i]); } }
static LONG WINAPI crashed(EXCEPTION_POINTERS *e) { printf("crash %lx at %p\nCMAP FAIL\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress); fflush(stdout); ExitProcess(1); }
int main(int c, char **v) {
    int rounds = c > 2 ? atoi(v[2]) : 20000; FILE *f = c > 1 ? fopen(v[1], "rb") : 0; if (!f) { puts("no font file"); return 2; }
    fseek(f, 0, SEEK_END); size = ftell(f); rewind(f); file = (BYTE *)malloc(size); fread(file, 1, size, f); fclose(f);
    SetUnhandledExceptionFilter(crashed);
    IDWriteFactory *w; DWriteCreateFactory(DWRITE_FACTORY_TYPE_ISOLATED, __uuidof(IDWriteFactory), (IUnknown **)&w); w->RegisterFontFileLoader(&loader);
    for (int i = 0; i < CHARS; i++) text[i] = chars[i] = 33 + i;
    w->CreateTextAnalyzer(&an);
    for (int i = 0; i < N; i++) { go[i] = CreateEvent(0, 0, 0, 0); done[i] = CreateEvent(0, 0, 0, 0); CreateThread(0, 0, worker, (void *)(INT_PTR)i, 0, 0); }
    DWORD t = GetTickCount(); int r = 0;
    for (; r <= rounds && GetTickCount() - t < 25000; r++) {
        IDWriteFontFile *ff; int key = r; if (FAILED(w->CreateCustomFontFileReference(&key, sizeof key, &loader, &ff))) { puts("no file"); return 2; }
        if (FAILED(w->CreateFontFace(DWRITE_FONT_FACE_TYPE_TRUETYPE, 1, &ff, 0, DWRITE_FONT_SIMULATIONS_NONE, &face))) { puts("no face"); return 2; }
        if (!r) { face->GetGlyphIndices(chars, CHARS, want); printf("glyph of 'A' %d\n", want['A' - 33]); if (!want['A' - 33]) return 2; if (!shape()) { puts("shaping differs with one thread"); return 2; } }
        else { spin = 0; for (int i = 0; i < N; i++) SetEvent(go[i]); WaitForMultipleObjects(N, done, TRUE, INFINITE); }
        face->Release(); ff->Release(); }
    printf("%d rounds, %ld wrong, %ld font pieces not given back, %lu ms\n%s\n", r - 1, wrong, parts, GetTickCount() - t, wrong || parts ? "CMAP FAIL" : "CMAP PASS"); fflush(stdout); ExitProcess(wrong || parts); }
