/* joysticks. compile it to libjoy.s */
#library "libjoy.n" j
#include "joy.h"

u8 joy(u8 port) {
  return portread(port) ^ 31;
}
s8 joyx(u8 port) {
  u8 j;
  j = joy(port);
  if (j & JOYLEFT) return -1;
  return j & JOYRIGHT ? 1 : 0;
}
s8 joyy(u8 port) {
  u8 j;
  j = joy(port);
  if (j & JOYUP) return -1;
  return j & JOYDOWN ? 1 : 0;
}
