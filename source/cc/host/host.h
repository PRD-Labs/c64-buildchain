/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef HRAW
#define HRAW 0
#endif
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int strncmp(const char*,const char*,unsigned long);
#undef getname
#define export hexport
#define many hmany
typedef uint8_t u8;typedef int8_t s8;typedef uint16_t u16;typedef int16_t s16;typedef uint32_t u32;typedef int32_t s32;typedef uint64_t u64;typedef int64_t s64;
#undef getname
static FILE *hf[8];
static char *hpath(char *n){static char b[64];sprintf(b,"%s",n);for(char*p=b;*p;p++){unsigned char c=*p;if(c>=0x41&&c<=0x5a)*p=c+32;if(c==44&&!strncmp(p,",p",2))*p=0;if(c==44&&!strncmp(p,",s",2))*p=0;}return b;}
#define gets hgets
static void print(char*s){for(;*s;s++)fputc(*s==13?10:*s,stderr);}
static void putch(int c){fputc(c==13?10:c,stderr);}
static void putdec(int n){fprintf(stderr,"%d",n);}
static void quit(int n){exit(n);}
static char*hargs[3];static int harg;
static char*hgets(char*b,int m){sprintf(b,"%s",hargs[harg++]);return b;}
static int raw[8];
static int dopen(int l,char*n,int w){raw[l]=w||HRAW;hf[l]=fopen(hpath(n),w?"wb":"rb");return hf[l]==0;}
static void dclose(int l){if(hf[l])fclose(hf[l]);hf[l]=0;}
static int dread(int l,char*b,int n){int k=fread(b,1,n,hf[l]);for(int i=0;i<k;i++)if(!raw[l]&&b[i]==10)b[i]=13;return k;}
static int dwrite(int l,char*b,int n){for(int i=0;i<n;i++)fputc((unsigned char)b[i],hf[l]);return n;}
static int fixch(int c){return c;}
static int tochar(int c){return c>='a'&&c<='z'?c-32:c>='A'&&c<='Z'?c+128:c;}
static void putbig(u64 n){fprintf(stderr,"%llu",(unsigned long long)n);}
static int dcommand(char*s){return 0;}
static int dopenx(int l,int d,int sa,char*n){return dopen(l,n,1);}
static int device(int n){return 8;}
static int dstatus(char*p){return 0;}
static void puthex(int n){fprintf(stderr,"%04x",n&65535);}
static FILE*mf;static void hmap(char*n,int v){if(!mf)mf=fopen("map","w");for(;*n;n++)fputc(*n,mf);fprintf(mf," %d\n",v);}
static int ccmain();int main(int c,char**v){hargs[0]=v[1];hargs[1]=c>2?v[2]:"";return ccmain();}
#define main ccmain
