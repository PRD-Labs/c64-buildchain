/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the sid chip: notes, effects, and music that plays by itself.

     sndopen();
     sndsound(0, SNDPULSE, 0, 9, 0, 0);
     sndnote(0, 48);                    voice 0 plays a middle c
     sndoff(0);
     sndclose();

   voices are 0, 1 and 2. notes: 0 is the lowest c, 12 more is an octave, 57 is
   the a with 440 hz, and 94 the highest.

   for music and effects sndtick has to be called for each picture: with
   irqframe(sndtick) of irq.h, or with irqwait(); sndtick(); in the main loop */
#ifndef SOUNDH
#define SOUNDH
#lib "libsnd.n"
#lib "libsnd.s"
#define SNDTRIANGLE 16
#define SNDSAW 32
#define SNDPULSE 64
#define SNDNOISE 128
#define SNDLOW 16
#define SNDBAND 32
#define SNDHIGH 64

void sndopen();                 /* silence, and the volume to 15 */
void sndclose();
void sndvolume(u8 v);           /* 0 to 15, for all */
/* what a voice sounds like. attack, decay, sustain and release are 0 to 15 */
void sndsound(u8 voice, u8 wave, u8 a, u8 d, u8 s, u8 r);
void sndwidth(u8 voice, u16 w); /* of a pulse, 0 to 4095. sndopen sets 2048 */
void sndnote(u8 voice, u8 note);
void sndfreq(u8 voice, u16 f);  /* any pitch, as the chip has it. for pal
                                   hz * 17.03, for ntsc hz * 16.4 */
void sndoff(u8 voice);          /* the note fades away as release says */
/* type: SNDLOW and so on. cut 0 to 2047, res 0 to 15. voices: a bit for each one
   that goes through it. type 0 = no filter */
void sndfilter(u8 type, u16 cut, u8 res, u8 voices);

/* an effect: from pitch f, step is added for each picture, n pictures long. the
   voice's music is quiet meanwhile, and goes on afterwards */
void sndeffect(u8 voice, u8 wave, u16 f, s16 step, u8 n);

/* music: a text for each voice. loop = 1: again and again
     c d e f g a b   notes. + or # after it is higher, - lower
     r               a rest
     4               after a note: a quarter. 1 2 4 8 16 32, 3 6 12 24 are triplets
     .               after that: half as long again
     l8              notes without a number are eighths. l4 at first
     o4              octave 0 to 7, 4 at first. > one up, < one down
     t120            quarters a minute, for all voices. 120 at first
     w2              wave: 1 triangle, 2 saw, 3 pulse, 4 noise
   the text has to stay where it is while it plays */
void sndplay(u8 voice, u8 *music, u8 loop);
void sndstop(u8 voice);
u8 sndbusy(u8 voice);           /* 1 = music is playing */
void sndtick();
#endif
