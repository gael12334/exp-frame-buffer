#include <stdio.h>
#include <stdlib.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

/*
 * Source: 
 * https://kevinboone.me/linuxfbc.html
 * 
 * References: 
 * https://www.kernel.org/doc/html/latest/fb/api.html
 */

int main(int argc, char** argv) {
  char* fbpath = "/dev/fb0";

  if(argc > 1) {
    fbpath = argv[1];
  }

  int fbfd = open(fbpath, O_RDWR);
  if(fbfd < 0) {
    puts("Where is the frame buffer?");
    return 1;
  }

  struct fb_var_screeninfo screen; 
  ioctl(fbfd, FBIOGET_VSCREENINFO, &screen);
  int xres = screen.xres;
  int yres = screen.yres;
  int pxsz = screen.bits_per_pixel >> 3;

  printf("%i %i %i\n", xres, yres, pxsz);
  

  size_t bufsz = xres * yres * pxsz;
  int prot = PROT_READ | PROT_WRITE;
  int flag = MAP_SHARED;
  uint32_t* buffer = mmap(NULL, bufsz, prot, flag, fbfd, 0);
  if(buffer == NULL) {
    puts("is the frame buffer available?");
    return 2;
  }
  
  int times = 0;
loop:
  for(int y = 0; y < 100; y++) {
    for(int x = 0; x < 100; x++) {
      memset(&buffer[y * xres + x], 255, sizeof(uint32_t));
    }
  }
  
  times++;
  if(times < 10000)
    goto loop;

  munmap(buffer, fbfd);
  close(fbfd);
  return 0;

  /*
  size_t blksz = xres * yres * pxsz;  
  int prot = PROT_READ | PROT_WRITE;
  int flags = MAP_SHARED;

  color24_t* ramblk = mmap(NULL, blksz, prot, flags, fb0_fd, 0);
  if(ramblk == NULL) {
    puts("mmap complained");
    return 3;
  }
  */
}
