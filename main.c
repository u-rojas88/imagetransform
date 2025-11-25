#include <stdio.h>
#include <stdlib.h>

#include "actions.h"
#include "image.h"

int
main(int argc, char *argv[])
{
  Image img, r;

  if (argc < ARGS) {
    printf("Error missing argument: must include one image file.\nUsage - main [file]\n");
    exit(0);
  }
  else if (argc > ARGS) {
    printf("Error too many arguments: must include only one image file.\nUsage - main [file]\n");
    exit(0);
  }
  
  double ratioy = 0.5;
  double ratiox = 0.5 * (8.0 / 18.0);
  read(&img, argv[1]);
  r = resize(img, ratiox, ratioy, NEAREST);
  toasciirgb(r, " --oW#", "out.txt");
  printstruct(r,0);

  return 0;
}
