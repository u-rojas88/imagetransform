#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "actions.h"
#include "image.h"

#define MAXLEN    512
#define MODE256   256
#define RESETCOLOR  "\33[0m"
#define ITEMLEN   20

static char *colors[][8] = {
  { "\33[0;30m", "\33[0;31m", "\33[0;32m", "\33[0;33m", "\33[0;34m", "\33[0;35m", "\33[0;36m", "\33[0;37m"},
  { "\33[1;30m", "\33[1;31m", "\33[1;32m", "\33[1;33m", "\33[1;34m", "\33[1;35m", "\33[1;36m", "\33[1;37m"},
};

static char buf[MAXLEN];
static char *bufp = buf;

static int slen(const char *);
static char btoc(double, const char *, int);
static void addchar(FILE *, const char);
static uchar** resamplingnearest(const Image, double, double);

int
slen(const char *s)
{
  const char *p = s;

  while (*p)
    p++;
  
  return p-s;
}

char
btoc(double pxavg, const char *chset, int width)
{
  int chpos = (pxavg/width) * slen(chset);

  return chset[chpos]; 
}

void
addchar(FILE *streamout, const char ch)
{
  if (bufp >= buf + MAXLEN-1) {
    *bufp = '\0';
    fprintf(streamout, "%s", buf);
    bufp = buf;
  }
  *bufp++ = ch;
}

void
toascii(const Image img, const char *chset, const char *filename)
{
  FILE *streamout = fopen(filename, "w"); 
  char ch, ansicode;
  uchar *px, *row;
  double pxavg;
  char item[ITEMLEN], *ip;
  
  for (int i=0; i < img.height; ++i) {
    row = img.pxls[i];
    for(int j=0; j < img.width; ++j) {
      px = &(row[j*img.channels]);
      pxavg = (px[0] + px[1] + px[2])/3.0;
      ch = btoc(pxavg, chset, MODE256);
      addchar(streamout, ch); 
    }
    bufp = '\0';
    if (bufp != buf) {
      fprintf(streamout, "%s", buf);
      bufp = buf;
    }
    fputc('\n', streamout);
  } 
  fclose(streamout);
}

void
toasciirgb(const Image img, const char *chset, const char *filename)
{
  FILE *streamout = fopen(filename, "w"); 
  char ch, ansicode;
  uchar *px, *row;
  double pxavg;
  char item[ITEMLEN], *ip;
  
  for (int i=0; i < img.height; ++i) {
    row = img.pxls[i];
    for(int j=0; j < img.width; ++j) {
      px = &(row[j*img.channels]);
      pxavg = (px[0] + px[1] + px[2])/3.0;
      ch = btoc(pxavg, chset, MODE256);
      if (ch == ' ')
        fprintf(streamout, "\x1b[48;2;%u;%u;%um%c\x1b[0m", px[0], px[1], px[2], ch);
      else
        fprintf(streamout, "\x1b[38;2;%u;%u;%um%c\x1b[0m", px[0], px[1], px[2], ch);
    }
    bufp = '\0';
    if (bufp != buf) {
      fprintf(streamout, "%s", buf);
      bufp = buf;
    }
    fputc('\n', streamout);
  } 
  fclose(streamout);
}

void
toasciiansi(const Image img, const char *chset, const char *filename)
{
  FILE *streamout = fopen(filename, "w"); 
  char ch, ansicode;
  uchar *px, *row;
  double pxavg;
  char item[ITEMLEN], *ip;
  
  for (int i=0; i < img.height; ++i) {
    row = img.pxls[i];
    for(int j=0; j < img.width; ++j) {
      px = &(row[j*img.channels]);
      pxavg = (px[0] + px[1] + px[2])/3.0;
      ch = btoc(pxavg, chset, MODE256);
    }
    bufp = '\0';
    if (bufp != buf) {
      fprintf(streamout, "%s", buf);
      bufp = buf;
    }
    fputc('\n', streamout);
  } 
  fclose(streamout);
}

Image
resize(const Image img, double scaleh, double scalew, enum resampling filter)
{
  Image r;

  r.height = img.height * scaleh;
  r.width = img.width * scalew;
  r.channels = img.channels;
  r.bitdepth = img.bitdepth;
  r.colortype = img.colortype;
  switch (filter) {
    case NEAREST:
      r.pxls = resamplingnearest(img, scaleh, scalew);
      break;
    default:
      printf("resize error: unsupported resampling filter %d\n", filter);
      break;
  };

  return r;
}

uchar **
resamplingnearest(const Image img, double scaleh, double scalew)
{
  uchar **rows, *row;
  int rh = scaleh * img.height, rw = scalew * img.width;
  int origx, origy;

  rows = malloc(sizeof(uchar *) * rh);
  for (int i = 0; i < rh; ++i)
    rows[i] = malloc(img.channels * sizeof(uchar) * rw);
  for (int y = 0; y < rh; ++y) {
    row = rows[y];
    for (int x = 0; x < rw; ++x) {
      origy = y/scaleh;
      origx = (img.channels * x)/scalew;
      memcpy(&row[x*img.channels], &img.pxls[origy][origx], sizeof(uchar)*img.channels);
    }
  }
  
  return rows; 
}



