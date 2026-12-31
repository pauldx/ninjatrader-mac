#define GL_SILENCE_DEPRECATION
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char*rd(const char*n){FILE*f=fopen(n,"r");char*b=calloc(1,1<<20);fread(b,1,(1<<20)-1,f);fclose(f);return b;}
static GLuint sh(GLenum t,const char*s){GLuint o=glCreateShader(t);glShaderSource(o,1,&s,0);glCompileShader(o);GLint k;glGetShaderiv(o,GL_COMPILE_STATUS,&k);if(!k){char l[4000];glGetShaderInfoLog(o,4000,0,l);printf("compile: %.600s\n",l);exit(1);}return o;}
int main(int c,char**v){CGLPixelFormatAttribute a[]={kCGLPFAOpenGLProfile,(CGLPixelFormatAttribute)kCGLOGLPVersion_GL4_Core,kCGLPFAAccelerated,0};CGLPixelFormatObj p;GLint n;CGLContextObj x;
if(CGLChoosePixelFormat(a,&p,&n)||!p){puts("no pf");return 1;}CGLCreateContext(p,0,&x);CGLSetCurrentContext(x);
char*fs=rd(v[2]);if(c>3){int skip=atoi(v[3]);char*m=strstr(fs,"void main()\n{\n");if(skip>=0){m+=14;while(skip--)m=strchr(m,'\n')+1;char*o=calloc(1,2<<20);memcpy(o,fs,m-fs);strcat(o,v[4]);strcat(o,"\n");strcat(o,m);fs=o;}}
GLuint g=glCreateProgram();glAttachShader(g,sh(GL_VERTEX_SHADER,rd(v[1])));glAttachShader(g,sh(GL_FRAGMENT_SHADER,fs));glLinkProgram(g);GLint k;glGetProgramiv(g,GL_LINK_STATUS,&k);if(!k){char l[4000];glGetProgramInfoLog(g,4000,0,l);printf("link: %s\n",l);return 1;}
GLuint t,f,va,u;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,0);glGenFramebuffers(1,&f);glBindFramebuffer(GL_FRAMEBUFFER,f);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,t,0);glViewport(0,0,16,16);
glGenVertexArrays(1,&va);glBindVertexArray(va);
float cb[36]={0};union{unsigned i;float f;}z;cb[5]=1;cb[8]=1;cb[11]=1;z.i=4;cb[20]=z.f;
glGenBuffers(1,&u);glBindBufferBase(GL_UNIFORM_BUFFER,3,u);glBufferData(GL_UNIFORM_BUFFER,sizeof cb,cb,GL_STATIC_DRAW);glUniformBlockBinding(g,glGetUniformBlockIndex(g,"block_ps_cb0"),3);
glUseProgram(g);
GLuint vi=glGetUniformBlockIndex(g,"block_vs_cb0");if(vi!=GL_INVALID_INDEX){float vc[16]={1,0,0,0, 0,1,0,0, 1,0,0,1, 0,1,0,-1};GLuint vu;glGenBuffers(1,&vu);glBindBufferBase(GL_UNIFORM_BUFFER,1,vu);glBufferData(GL_UNIFORM_BUFFER,64,vc,GL_STATIC_DRAW);glUniformBlockBinding(g,vi,1);
float q[]={0,0,6,0,0,6};GLuint b;glGenBuffers(1,&b);glBindBuffer(GL_ARRAY_BUFFER,b);glBufferData(GL_ARRAY_BUFFER,sizeof q,q,GL_STATIC_DRAW);glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,0,0,0);
glUniform4f(glGetUniformLocation(g,"pos_fixup"),1,1,0,0);}char s[32];for(int i=0;i<4;i++){sprintf(s,"ps_sampler%d",i);glUniform1i(glGetUniformLocation(g,s),i);}
{const char*m=getenv("TB");int mode=m?atoi(m):0;GLuint bt,bb;unsigned char*z=calloc(1,1<<20);
if(mode){for(int i=0;i<4;i++){glActiveTexture(GL_TEXTURE0+i);glGenTextures(1,&bt);glBindTexture(GL_TEXTURE_BUFFER,bt);
int sz=(int[]){0,0,4,16,64,256,4096,65536}[mode&7];if((mode&7)>1){glGenBuffers(1,&bb);glBindBuffer(GL_TEXTURE_BUFFER,bb);glBufferData(GL_TEXTURE_BUFFER,sz,z,GL_STATIC_DRAW);glTexBuffer(GL_TEXTURE_BUFFER,mode&8?GL_RGBA32F:GL_RGBA8,bb);glBindBuffer(GL_TEXTURE_BUFFER,0);if(mode&16)glDeleteBuffers(1,&bb);}}}}
glClearColor(.2,.2,.2,.2);glClear(GL_COLOR_BUFFER_BIT);glDrawArrays(GL_TRIANGLES,0,3);unsigned char o[4];glReadPixels(8,8,1,1,GL_RGBA,GL_UNSIGNED_BYTE,o);printf("rgba %d %d %d %d  err %x\n",o[0],o[1],o[2],o[3],glGetError());}
