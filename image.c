#include <stdio.h>
#include <png.h>
#include <stdlib.h>

#include "image.h"

int
read(Image *img, const char *filename)
{
  FILE *streamin;
  uchar header[8];

  streamin = fopen(filename, "rb");
  if (!streamin) {
    printf("error opening file: %s not found", filename);
    exit(0);
  }
  fread(header, 1, 8, streamin);
  if (!png_sig_cmp(header, 0, 8)) {
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    png_infop info = png_create_info_struct(png);
    png_init_io(png, streamin);
    png_set_sig_bytes(png, 8);
    png_read_info(png, info);
    img->colortype = png_get_color_type(png, info);
    img->height = png_get_image_height(png, info);
    img->width = png_get_image_width(png, info);
    img->bitdepth = png_get_bit_depth(png, info);
    if (img->colortype == PNG_COLOR_TYPE_PALETTE)
      png_set_palette_to_rgb(png);
    if (img->colortype == PNG_COLOR_TYPE_GRAY)
      png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
    if (img->colortype == PNG_COLOR_TYPE_GRAY)
      png_set_gray_to_rgb(png);
    png_read_update_info(png, info);
    img->channels = png_get_channels(png, info);
    img->pxls = (uchar **)malloc(img->height * sizeof(uchar *));
    for (int i=0; i < img->height; ++i)
      img->pxls[i] = (uchar *)malloc(png_get_rowbytes(png,info));
    png_read_image(png, img->pxls);
    
    png_destroy_read_struct(&png, &info, NULL);
  }
  else {
    printf("Error: unsupported file type %s\n", filename);
  }
  
  fclose(streamin);

  return 1;
}

void
printstruct(const Image img, int px)
{
  printf("Image Data\n\nheight: %d\nwidth: %d\ncolortype: %d\nbitdepth: %d\nchannels: %d\n\n", 
      img.height, img.width, img.colortype, img.bitdepth, img.channels);
  if (px) {
    for (int y = 0; y < img.height; ++y)
      for (int x = 0; x < img.width; ++x) {
        printf("(");
        for(int i = 0; i < img.channels; ++i)
          printf(i == img.channels-1 ? "%u" : "%u, ", img.pxls[y][x+i]);
        printf(x == img.width-1 ? ")\n" : ") ");
      }
  }
}
