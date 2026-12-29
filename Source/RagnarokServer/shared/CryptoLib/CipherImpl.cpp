/* $Header: /Library.root/Servers/Character_net3/CharCipher.cpp 2     04-10-01 3:57p Kare $
 * $Log: /Library.root/Servers/Character_net3/CharCipher.cpp $
 * 
 * 2     04-10-01 3:57p Kare
 * Keyword Expansion 추가
 *
 */

#include "CipherImpl.h"
#include <string.h>



#pragma warning ( disable : 4996 )

//============================================================================
// Mac Guffin Block Cipher
// MacGuffin Cipher 
// 10/3/94 - Matt Blaze 
// (fast, unrolled version) 
//============================================================================
#ifdef USE_MACGUFFIN
#define TSIZE (1<<16) 
/* the 8 s-boxes, expanded to put the output bits in the right 
* places. note that these are the des s-boxes (in left-right, 
* not canonical, order), but with only the ''outer'' two output 
* bits. */ 

#pragma warning(disable: 4244)
unsigned short sboxes[8][64] = {
/* 0 (S1) */ 
    {0x0002, 0x0000, 0x0000, 0x0003, 0x0003, 0x0001, 0x0001, 0x0000, 
    0x0000, 0x0002, 0x0003, 0x0000, 0x0003, 0x0003, 0x0002, 0x0001, 
    0x0001, 0x0002, 0x0002, 0x0000, 0x0000, 0x0002, 0x0002, 0x0003, 
    0x0001, 0x0003, 0x0003, 0x0001, 0x0000, 0x0001, 0x0001, 0x0002, 
    0x0000, 0x0003, 0x0001, 0x0002, 0x0002, 0x0002, 0x0002, 0x0000, 
    0x0003, 0x0000, 0x0000, 0x0003, 0x0000, 0x0001, 0x0003, 0x0001, 
    0x0003, 0x0001, 0x0002, 0x0003, 0x0003, 0x0001, 0x0001, 0x0002, 
    0x0001, 0x0002, 0x0002, 0x0000, 0x0001, 0x0000, 0x0000, 0x0003},
/* 1 (S2) */ 
    {0x000c, 0x0004, 0x0004, 0x000c, 0x0008, 0x0000, 0x0008, 0x0004, 
    0x0000, 0x000c, 0x000c, 0x0000, 0x0004, 0x0008, 0x0000, 0x0008, 
    0x000c, 0x0008, 0x0004, 0x0000, 0x0000, 0x0004, 0x000c, 0x0008, 
    0x0008, 0x0000, 0x0000, 0x000c, 0x0004, 0x000c, 0x0008, 0x0004, 
    0x0000, 0x000c, 0x0008, 0x0008, 0x0004, 0x0008, 0x000c, 0x0004, 
    0x0008, 0x0004, 0x0000, 0x000c, 0x000c, 0x0000, 0x0004, 0x0000, 
    0x0004, 0x000c, 0x0008, 0x0000, 0x0008, 0x0004, 0x0000, 0x0008, 
    0x000c, 0x0000, 0x0004, 0x0004, 0x0000, 0x0008, 0x000c, 0x000c},
/* 2 (S3) */ 
    {0x0020, 0x0030, 0x0000, 0x0010, 0x0030, 0x0000, 0x0020, 0x0030, 
    0x0000, 0x0010, 0x0010, 0x0000, 0x0030, 0x0000, 0x0010, 0x0020, 
    0x0010, 0x0000, 0x0030, 0x0020, 0x0020, 0x0010, 0x0010, 0x0020, 
    0x0030, 0x0020, 0x0000, 0x0030, 0x0000, 0x0030, 0x0020, 0x0010,
    0x0030, 0x0010, 0x0000, 0x0020, 0x0000, 0x0030, 0x0030, 0x0000, 
    0x0020, 0x0000, 0x0030, 0x0030, 0x0010, 0x0020, 0x0000, 0x0010, 
    0x0030, 0x0000, 0x0010, 0x0030, 0x0000, 0x0020, 0x0020, 0x0010, 
    0x0010, 0x0030, 0x0020, 0x0010, 0x0020, 0x0000, 0x0010, 0x0020},
/* 3 (S4) */ 
    {0x0040, 0x00c0, 0x00c0, 0x0080, 0x0080, 0x00c0, 0x0040, 0x0040, 
    0x0000, 0x0000, 0x0000, 0x00c0, 0x00c0, 0x0000, 0x0080, 0x0040, 
    0x0040, 0x0000, 0x0000, 0x0040, 0x0080, 0x0000, 0x0040, 0x0080, 
    0x00c0, 0x0040, 0x0080, 0x0080, 0x0000, 0x0080, 0x00c0, 0x00c0, 
    0x0080, 0x0040, 0x0000, 0x00c0, 0x00c0, 0x0000, 0x0000, 0x0000, 
    0x0080, 0x0080, 0x00c0, 0x0040, 0x0040, 0x00c0, 0x00c0, 0x0080, 
    0x00c0, 0x00c0, 0x0040, 0x0000, 0x0040, 0x0040, 0x0080, 0x00c0, 
    0x0040, 0x0080, 0x0000, 0x0040, 0x0080, 0x0000, 0x0000, 0x0080},
/* 4 (S5) */ 
    {0x0000, 0x0200, 0x0200, 0x0300, 0x0000, 0x0000, 0x0100, 0x0200, 
    0x0100, 0x0000, 0x0200, 0x0100, 0x0300, 0x0300, 0x0000, 0x0100, 
    0x0200, 0x0100, 0x0100, 0x0000, 0x0100, 0x0300, 0x0300, 0x0200, 
    0x0300, 0x0100, 0x0000, 0x0300, 0x0200, 0x0200, 0x0300, 0x0000, 
    0x0000, 0x0300, 0x0000, 0x0200, 0x0100, 0x0200, 0x0300, 0x0100, 
    0x0200, 0x0100, 0x0300, 0x0200, 0x0100, 0x0000, 0x0200, 0x0300, 
    0x0300, 0x0000, 0x0300, 0x0300, 0x0200, 0x0000, 0x0100, 0x0300, 
    0x0000, 0x0200, 0x0100, 0x0000, 0x0000, 0x0100, 0x0200, 0x0100},
/* 5 (S6) */ 
    {0x0800, 0x0800, 0x0400, 0x0c00, 0x0800, 0x0000, 0x0c00, 0x0000, 
    0x0c00, 0x0400, 0x0000, 0x0800, 0x0000, 0x0c00, 0x0800, 0x0400, 
    0x0000, 0x0000, 0x0c00, 0x0400, 0x0400, 0x0c00, 0x0000, 0x0800, 
    0x0800, 0x0000, 0x0400, 0x0c00, 0x0400, 0x0400, 0x0c00, 0x0800, 
    0x0c00, 0x0000, 0x0800, 0x0400, 0x0c00, 0x0000, 0x0400, 0x0800, 
    0x0000, 0x0c00, 0x0800, 0x0400, 0x0800, 0x0c00, 0x0400, 0x0800, 
    0x0400, 0x0c00, 0x0000, 0x0800, 0x0000, 0x0400, 0x0800, 0x0400, 
    0x0400, 0x0000, 0x0c00, 0x0000, 0x0c00, 0x0800, 0x0000, 0x0c00},
/* 6 (S7) */ 
    {0x0000, 0x3000, 0x3000, 0x0000, 0x0000, 0x3000, 0x2000, 0x1000, 
    0x3000, 0x0000, 0x0000, 0x3000, 0x2000, 0x1000, 0x3000, 0x2000, 
    0x1000, 0x2000, 0x2000, 0x1000, 0x3000, 0x1000, 0x1000, 0x2000, 
    0x1000, 0x0000, 0x2000, 0x3000, 0x0000, 0x2000, 0x1000, 0x0000, 
    0x1000, 0x0000, 0x0000, 0x3000, 0x3000, 0x3000, 0x3000, 0x2000, 
    0x2000, 0x1000, 0x1000, 0x0000, 0x1000, 0x2000, 0x2000, 0x1000, 
    0x2000, 0x3000, 0x3000, 0x1000, 0x0000, 0x0000, 0x2000, 0x3000, 
    0x0000, 0x2000, 0x1000, 0x0000, 0x3000, 0x1000, 0x0000, 0x2000},
/* 7 (S8) */ 
    {0xc000, 0x4000, 0x0000, 0xc000, 0x8000, 0xc000, 0x0000, 0x8000, 
    0x0000, 0x8000, 0xc000, 0x4000, 0xc000, 0x4000, 0x4000, 0x0000, 
    0x8000, 0x8000, 0xc000, 0x4000, 0x4000, 0x0000, 0x8000, 0xc000, 
    0x4000, 0x0000, 0x0000, 0x8000, 0x8000, 0xc000, 0x4000, 0x0000, 
    0x4000, 0x0000, 0xc000, 0x4000, 0x0000, 0x8000, 0x4000, 0x4000, 
    0xc000, 0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x0000, 0xc000, 
    0x0000, 0xc000, 0x0000, 0x8000, 0x8000, 0xc000, 0xc000, 0x0000, 
    0xc000, 0x4000, 0x4000, 0x4000, 0x4000, 0x0000, 0x8000, 0xc000}
};

/* table of s-box outputs, expanded for 16 bit input. 
* this one table includes all 8 sboxes - just mask off 
* the output bits not in use. */ 
unsigned short stable[TSIZE]; 

/* we exploit two features of the s-box input & output perms ?
* first, each s-box uses as input two different bits from each 
* of the three registers in the right side, and, second, 
* for each s-box there is another-sbox with no common input bits 
* between them. therefore we can lookup two s-box outputs in one 
* probe of the table. just mask off the approprate input bits 
* in the table below for each of the three registers and OR 
* together for the table lookup index. 
* these masks are also available below in #defines, for better 
* lookup speed in unrolled loops. */ 
unsigned short lookupmasks[4][3] = {
    /* a , b , c */ 
    {0x0036, 0x06c0, 0x6900}, /* s1+s2 */ 
    {0x5048, 0x2106, 0x8411}, /* s3+s4 */ 
    {0x8601, 0x4828, 0x10c4}, /* s5+s7 */ 
    {0x2980, 0x9011, 0x022a}  /* s6+s8 */ 
};

/* this table contains the corresponding output masks for the 
* lookup procedure mentioned above. 
* (similarly available below in #defines). */ 
unsigned short outputmasks[4] = {
    0x000f /*s1+s2*/, 0x00f0 /*s3+s4*/, 
    0x3300 /*s5+s7*/, 0xcc00 /*s6+s8*/
};

/* input and output lookup masks (see above) */ 
/* s1+s2 */ 
#define IN00 0x0036 
#define IN01 0x06c0 
#define IN02 0x6900 
#define OUT0 0x000f 
/* s3+s4 */ 
#define IN10 0x5048 
#define IN11 0x2106 
#define IN12 0x8411 
#define OUT1 0x00f0 
/* s5+s7 */ 
#define IN20 0x8601 
#define IN21 0x4828 
#define IN22 0x10c4 
#define OUT2 0x3300 
/* s6+s8 */ 
#define IN30 0x2980 
#define IN31 0x9011 
#define IN32 0x022a 
#define OUT3 0xcc00 

/* 
* initialize the macguffin s­box tables. 
* this takes a while, but is only done once. 
*/ 
void mcg_init() 
{
    unsigned int i,j; 
   // int b; 
    /* 
    * input permutation for the 8 s-boxes. 
    * each row entry is a bit position from 
    * one of the three right hand registers, 
    * as follows: 
    * a,a,b,b,c,c 
    */ 
    static int sbits[8][6] = {
        {2,5,6,9,11,13},
        {1,4,7,10,8,14},
        {3,6,8,13,0,15},
        {12,14,1,2,4,10},
        {0,10,3,14,6,12},
        {7,8,12,15,1,5},
        {9,15,5,11,2,7},
        {11,13,0,4,3,9}
    };
    for (i=0; i<TSIZE; i++) {
        stable[i]=0; 
        for (j=0; j<8; j++) 
        stable[i] |=
            sboxes[j][((i>>sbits[j][0])&1) 
            | (((i>>sbits[j][1])&1)<<1) 
            | (((i>>sbits[j][2])&1)<<2) 
            | (((i>>sbits[j][3])&1)<<3) 
            | (((i>>sbits[j][4])&1)<<4) 
            | (((i>>sbits[j][5])&1)<<5)]; 
    }
}

/* 
* expand key to ek 
*/ 
void mcg_keyset(unsigned char* key,mcg_key* ek) 
{
    int i,j; 
    unsigned char k[2][8]; 
    mcg_init(); 
    strncpy((char*)k[0],(const char*)&key[0],8);
    strncpy((char*)k[1],(const char*)&key[8],8);
    //bcopy(&key[0],k[0],8); 
    //bcopy(&key[8],k[1],8); 
    for (i=0; i<KSIZE; i++) 
        ek->val[i]=0; 
    for (i=0; i<2; i++) 
        for (j=0; j<32; j++) {
        mcg_block_encrypt(k[i],ek); 
        ek->val[j*3] ^= k[i][0] | (k[i][1]<<8); 
        ek->val[j*3+1] ^= k[i][2] | (k[i][3]<<8); 
        ek->val[j*3+2] ^= k[i][4] | (k[i][5]<<8); 
        }
}

/* 
* codebook encrypt one block with given expanded key 
*/ 
void mcg_block_encrypt(unsigned char* blk,mcg_key* key) 
{ 
    unsigned short r0, r1, r2, r3, a, b, c; 
    int i; 
    unsigned short *ek; 
    /* copy cleartext into local words */ 
    r0=blk[0] | (blk[1]<<8); 
    r1=blk[2] | (blk[3]<<8); 
    r2=blk[4] | (blk[5]<<8); 
    r3=blk[6] | (blk[7]<<8); 
    ek = &(key->val[0]); 
    /* round loop, unrolled 4x */ 
    for (i=0; i<(ROUNDS/4); i++) {
        a = r1 ^ *(ek++); b = r2 ^ *(ek++); c = r3 ^ *(ek++); 
        r0 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        a = r2 ^ *(ek++); b = r3 ^ *(ek++); c = r0 ^ *(ek++); 
        r1 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        a = r3 ^ *(ek++); b = r0 ^ *(ek++); c = r1 ^ *(ek++); 
        r2 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        a = r0 ^ *(ek++); b = r1 ^ *(ek++); c = r2 ^ *(ek++); 
        r3 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
    }
    /* copy 4 encrypted words back to output */ 
    blk[0] = r0; blk[1] = r0>>8; 
    blk[2] = r1; blk[3] = r1>>8; 
    blk[4] = r2; blk[5] = r2>>8; 
    blk[6] = r3; blk[7] = r3>>8; 
}

/* 
* codebook decrypt one block with given expanded key 
*/ 
void mcg_block_decrypt(unsigned char *blk,mcg_key* key) 
{
    unsigned short r0, r1, r2, r3, a, b, c; 
    int i; 
    unsigned short *ek; 

    /* copy ciphertext to 4 local words */ 
    r0=blk[0] | (blk[1]<<8); 
    r1=blk[2] | (blk[3]<<8); 
    r2=blk[4] | (blk[5]<<8); 
    r3=blk[6] | (blk[7]<<8); 
    ek = &(key->val[KSIZE]); 
    /* round loop, unrolled 4x */ 
    for (i=0; i<(ROUNDS/4); ++i) {
        c = r2 ^ *(--ek); b = r1 ^ *(--ek); a = r0 ^ *(--ek); 
        r3 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        c = r1 ^ *(--ek); b = r0 ^ *(--ek); a = r3 ^ *(--ek); 
        r2 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        c = r0 ^ *(--ek); b = r3 ^ *(--ek); a = r2 ^ *(--ek); 
        r1 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
        c = r3 ^ *(--ek); b = r2 ^ *(--ek); a = r1 ^ *(--ek); 
        r0 ^= ((OUT0 & stable[(a & IN00) | (b & IN01) | (c & IN02)]) 
            | (OUT1 & stable[(a & IN10) | (b & IN11) | (c & IN12)]) 
            | (OUT2 & stable[(a & IN20) | (b & IN21) | (c & IN22)]) 
            | (OUT3 & stable[(a & IN30) | (b & IN31) | (c & IN32)])); 
    }
    /* copy decrypted bits back to output */ 
    blk[0] = r0; blk[1] = r0>>8; 
    blk[2] = r1; blk[3] = r1>>8; 
    blk[4] = r2; blk[5] = r2>>8; 
    blk[6] = r3; blk[7] = r3>>8; 
}
#endif //USE_MACGUFFIN
//============================================================================


//============================================================================
// snefru 
//============================================================================
#ifdef USE_SNEFRU
//#define EXTRA_FUNC
/*
  This is an implementation of Snefru. Snefru is a one-way hash
  function that provides authentication. It does not provide secrecy.
  
  Snefru is named after a Pharaoh of ancient Egypt.
  
  Copyright (c) Xerox Corporation 1989. All rights reserved.
  
  License to copy and use this software is granted provided that it is
  identified as the "Xerox Secure Hash Function" in all material mentioning
  or referencing this software or this hash function.
  
  License is also granted to make and use derivative works provided that such
  works are identified as "derived from the Xerox Secure Hash Function" in
  all material mentioning or referencing the derived work.
  
  Xerox Corporation makes no representations concerning either the
  merchantability of this software or the suitability of this software for
  any particular purpose.  It is provided "as is" without express or implied
  warranty of any kind.
  
  These notices must be retained in any copies of any part of this software.
  
  Updated information about Snefru is available from arisia.xerox.com in
  directory /pub/hash by anonymous FTP.  The README file provides a quick
  introduction.

  This is version 2.5a, November 29, 1990.
  Version 2.5a provides a reasonably understandable and efficient
	implementation of Snefru.  Further, this version provides
	8 passes.  While 4 pass Snefru has not been broken, the use
	of 4 pass Snefru for production use is not recommended at
	this time.  Further study of the security of Snefru is
	required before production use is advisable.
  
  This program reads from the standard input until EOF is reached (the first
  "read" that returns 0 bytes).  The data on the standard input is "hashed"
  with a cryptographically secure one-way hash function (also known as a
  "message digest", "fingerprint", "Manipulation Detection Code" or "MDC").
  The hash is then printed on the standard output.
  
  The input can be of any size.  The output is 128 bits printed as 32
  characters in hex.  The output size can be changed to 256 bits be setting
  the parameter OUTPUT_BLOCK_SIZE to 8.  (The 8 indicates the number of
  32-bit words in the output).
  
  The primary use of one-way hash functions is to determine if there have been
  any unauthorized, malicious, or accidental changes made to a file.  For
  example, if an executable program file produces the hash "209884c4
  2e89d967 5456ac0e 61269550", then any change to that program file will
  cause the hash to be changed.  Thus, the tampering can be detected by
  comparing the current output value with the previously computed (and
  presumably correct) output value.
  
  Hash512 is the centrol routine in this program.  It is used in this program in
  a linear fashion -- i.e., a sequential file is hashed down by repeated
  applications of Hash512.  Changing a single bit in the file would then
  require completely re-computing the hash from the point of change onward.
  
  Hash512 can be used in a tree-structured fashion to authenticate a large table
  of data. This would imply that changing a single bit would not force a
  complete re-computation of the hash value, but would instead require only
  log n re-computations of Hash512 to "patch up" the changes along the path
  from the root to the changed leaf entry. A tree-structured application
  also has the advantage that any single entry in the table can subsequently
  be authenticated by someone who knows only the "authentication path" from
  the root of the tree to the leaf entry.  These concepts are discussed more
  thoroughly in "Secrecy, Authentication, and Public Key Systems" by Ralph
  C. Merkle, UMI Research Press, 1982 (see particularly Chapter 2, "One Way
  Hash Functions").  The use of a tree-structured pattern of applications of
  a one-way hash function is covered by U.S. Patent #4,309,569, "Method of
  Providing Digital Signatures" (contact Stanford University, Office of
  Technology Licensing).
  
  
  At the present time (November 29, 1990) the author knows of no method for
  "breaking" this one-way function, (i.e., finding two input files that
  produce the same output value).
  
  We recommend against the use of output sizes smaller than 128 bits, and
  against the use of an input that is less than 2 (two) words larger than
  the size of the output.  When the input size equals the output size,
  Snefru suffers a serious degradation in security (an observation due to
  Coppersmith).

  Further study and validation of the security of Snefru is required prior
  to production use.
  
  If anyone using this program finds two different inputs that produce the same
  output, please contact Ralph C. Merkle via E-mail (merkle@xerox.com) or
  via normal mail at: Xerox PARC 3333 Coyote Hill Road Palo Alto, CA 94304
  (415) 494-4000
  
  
  See the paper "A Fast Software One Way Hash Function" by Ralph C. Merkle,
  to appear in The Journal of Cryptology, for a more detailed explanation.
  
  The following test cases were taken directly from a terminal, and can be used
  to verify the correct functioning of an implementation of Snefru.  The
  first input is simply a carriage return followed by control-d.  The second
  input is "1" followed by carriage return followed by control-d, the third
  input is "12" followed by carriage return followed by control-d, etc.
  (In some cases, two control-d's will be required).

Note that the test cases given are from 8-pass Snefru (e.g., SECURITY_LEVEL=8)

% ./snefru

 d9fcb317 1c097fbb a8c8f12a a0906bad
% ./snefru
1
 44ec420c e99c1f62 feb66c53 c24ae453
% ./snefru
12
 7182051a a852ef6f ba4b6c9c 9b79b317
% ./snefru
123
 bc3a50af 82bf56d6 a64732bc 7b050a93
% ./snefru
1234
 c5b8a049 85a8eadf b4331a89 88752b77
% ./snefru
12345
 d559a2b6 2f6f4411 1324f852 08723707
% ./snefru
123456
 6cfb5e8f 1da02bd1 67b01e48 16686c30
% ./snefru
1234567
 29aa4832 5f275a8a 7a01ba15 43c54ba5
% ./snefru
12345678
 be862a6b 68b7df88 7ebe0031 9cbc4a47
% ./snefru
123456789
 6103721c cd8ad565 d68e90b0 f8906163
% 


The following outputs were obtained after the program was
compiled with OUTPUT_BLOCK_SIZE set to 8.  This can be done
by using the -D option on cc, as:
cc -o snefru256 -DOUTPUT_BLOCK_SIZE=8 snefru.c

Note that the test cases given are from 8-pass Snefru (e.g., SECURITY_LEVEL=8)

% ./snefru256

 2e02687f 0d45d5b9 b50cb68c 3f33e684 3d618a1a ca2d0689 3d3eb4e3 026b5732
% ./snefru256
1
 bfea4a05 a2a2ef15 c736d114 598a20b9 d9bd4d66 b661e6b0 5ecf6a77 37bdc58c
% ./snefru256
12
 ac677d69 761ade3f 189c7aef 106d5fe7 392d324e 19cc76d5 db4a2c05 f2cc2cc5
% ./snefru256
123
 061c76aa 1db4a22c 0e42945e 26c48499 b5400162 e08c640b e05d3c00 7c44793d
% ./snefru256
1234
 1e87fe1d 9c927e9e 24be85e3 cc733598 73541640 a6261793 ce5a9749 53113f5e
% ./snefru256
12345
 1b59927d 85a9349a 87796620 fe2ff401 a06a7ba4 8794498e bab978ef c3a68912
% ./snefru256
123456
 28e9d9bc 35032b68 faeda881 01ecb252 4317e9da 111b0e3e 70941072 12d9cf72
% ./snefru256
1234567
 f7fff4ee 74fd1b8d 6b3267f8 4e47e007 f029d13b 8af7e37e 34d13b46 9b8f248f
% ./snefru256
12345678
 ee7d64b0 102b2205 e9892661 3b200185 559d08be 6ad787da 717c9687 44e11af3
% ./snefru256
123456789
 4ca72639 e40e9ab9 c0c3f523 c4449b39 11632d37 4c124d77 02192ec2 e4e0b7a3
% 

  Note that "word32" MUST be 32 bits
  
  Implementor:  Ralph C. Merkle
  
 */

#pragma warning(disable: 4267 4101 4018)
#include <stdio.h>
#define INPUT_BLOCK_SIZE  16	/* size in 32-bit words of an input block to
				 * the hash routine  */
/*
 * OUTPUT_BLOCK_SIZE may be set to either 4 or 8.  8 should provide
 * a higher level of security (if we presume Snefru can only be broken
 * by a brute force attack, than an output size of 8 words or 256 bits
 * would require some 2**128 operations to break).  The default is 4.
 * This parameter can be changed with the -DOUTPUT_BLOCK_SIZE=8
 * command line option to the C compiler.
 */
#ifndef OUTPUT_BLOCK_SIZE
#define OUTPUT_BLOCK_SIZE  4	/* size in 32-bit words of an output block
				 * from the hash routine */
#endif
#define	CHUNK_SIZE (INPUT_BLOCK_SIZE - OUTPUT_BLOCK_SIZE)
/* generate a mask with log-to-the-base-2(INPUT_BLOCK_SIZE) "1" bits  */
#define MASK (INPUT_BLOCK_SIZE - 1)

#define round_snefru(L,C,N,SB)	SBE=SB[C&0xffL];L^=SBE;N^=SBE
#define rotate(B)	B=(B>>shift) | (B<<leftShift)

/*
 * The following parameter can be set to 2 thru 8. 8 represents higher
 * security, and is one fourth the speed of 2.  Default is 8.  This
 * parameter can be changed by the -DSECURITY_LEVEL=<n> command
 * line option to the C compiler. 
 */
#ifndef SECURITY_LEVEL
#define SECURITY_LEVEL 8
#endif
#define MAX_SBOX_COUNT 16

/*  Identify this version for the "what" command */
//char ident[] ="@(#) Snefru Version 2.5a November 29, 1990";

typedef unsigned long int word32;
/* The standard S-Box  */
word32 standardSBoxes[MAX_SBOX_COUNT][256]= {

 {  /* Start of S Box 0  */

/*   0*/ 0x7d8ea231L, 0x8bb72abaL, 0xd30a00e9L, 0x8d9f4cd6L, 0x927ff9acL, 
/*   5*/ 0x1cb42e53L, 0x3366e403L, 0xef8f46a6L, 0x3c485b76L, 0x40982c5aL, 
/*  10*/ 0x259bc47dL, 0xd5575ad6L, 0x78d7c88fL, 0x174447a1L, 0xab96cf35L, 
/*  15*/ 0x6ee67a44L, 0x484e50f7L, 0x62c77c47L, 0xc569e55dL, 0x8a5db512L, 
/*  20*/ 0xaa8df4bfL, 0x5f11bc4dL, 0x711206b5L, 0x399a0b3fL, 0xa192a3d6L, 
/*  25*/ 0xc0421881L, 0xb193437bL, 0x8caf6cbcL, 0x3a8f7e3cL, 0xe44b8f25L, 
/*  30*/ 0x94ec9b91L, 0x628cd977L, 0x574343f1L, 0x8c1a0229L, 0xfa1b0ef6L, 
/*  35*/ 0xdb4f6192L, 0x07de3416L, 0xc7b19f6bL, 0xf4027dbaL, 0xd7da040cL, 
/*  40*/ 0x5a30407aL, 0x8430380dL, 0x90d006ceL, 0x673bb3d5L, 0x306a573dL, 
/*  45*/ 0xf675fcfeL, 0xb176ab20L, 0x9a758deeL, 0xaa7b8a4fL, 0xeaa2cc3eL, 
/*  50*/ 0x74f26be2L, 0x50855256L, 0xa753c8a1L, 0x7296b6ddL, 0xca3627f4L, 
/*  55*/ 0xa96d421dL, 0x47131152L, 0x8d51acbcL, 0xa4510d54L, 0x961c4d33L, 
/*  60*/ 0x6a998562L, 0x4bf4bdfaL, 0x1144ff04L, 0x15926499L, 0x31f7f5c1L, 
/*  65*/ 0x8c6eda97L, 0x211d0d13L, 0x28ff865dL, 0x8b2d8f70L, 0x61bf0174L, 
/*  70*/ 0xc5ae1571L, 0xcf24c361L, 0x6829257eL, 0xd9c754bfL, 0xfc16492fL, 
/*  75*/ 0xf8201cd5L, 0xe80de7dbL, 0xd4b6a24aL, 0xc655882bL, 0xc5038087L, 
/*  80*/ 0xfca8b387L, 0x637d2c24L, 0x137cd277L, 0x25ad0f99L, 0xa32a9b83L, 
/*  85*/ 0x941ba06eL, 0x035a4723L, 0x192f89faL, 0xdd848eeeL, 0x597130e6L, 
/*  90*/ 0x871fc82dL, 0xaf783ebbL, 0xaaa48c88L, 0xa2bdebceL, 0xaebb5487L, 
/*  95*/ 0xc9a8efbaL, 0x0baca681L, 0x8dc1a206L, 0x581ffb20L, 0x76afbb19L, 
/* 100*/ 0xff7bdbdaL, 0x0cac738cL, 0x965abd28L, 0xb67e92c7L, 0x86121b82L, 
/* 105*/ 0x1e6e6062L, 0x675c8b70L, 0x8a1485d4L, 0xa0907689L, 0xb3f86897L, 
/* 110*/ 0xcb456416L, 0xf1818221L, 0x5ee5ddcfL, 0xeb587c1bL, 0xc2f6581cL, 
/* 115*/ 0xfbd6abddL, 0x9f015e75L, 0xb7809afeL, 0x5d8e6862L, 0x98f1d0d8L, 
/* 120*/ 0x73f4fb6aL, 0x1690d411L, 0x7aed8206L, 0xb9e41f32L, 0xeabf94beL, 
/* 125*/ 0x08761993L, 0x2b13b8faL, 0x7dbe6adcL, 0xe5515751L, 0x8e248974L, 
/* 130*/ 0x7011f94dL, 0xc440d0d4L, 0x73ca2644L, 0xa6a9f595L, 0x57f656dfL, 
/* 135*/ 0xaeb8512dL, 0xa41b0086L, 0x52057c14L, 0xc2a2cdd1L, 0x2cf8eed4L, 
/* 140*/ 0x58220527L, 0x92391ee3L, 0xd0254011L, 0x2c1f95caL, 0xa0110617L, 
/* 145*/ 0x6434cb01L, 0x6170dfa1L, 0xc10e4810L, 0x9bd82257L, 0xda06847fL, 
/* 150*/ 0x96a18891L, 0x08c317b5L, 0x096569f6L, 0xd3bf684cL, 0x6daa4ddfL, 
/* 155*/ 0xc250f0baL, 0x1bdaabd4L, 0x6f205767L, 0xb87b1d7dL, 0x20b5f5fdL, 
/* 160*/ 0xbf060911L, 0x8e7751d3L, 0xa712f85aL, 0x11f0f590L, 0xf71971aeL, 
/* 165*/ 0x41a667adL, 0x2891fe96L, 0x96031082L, 0xb203f69aL, 0x979d98c7L, 
/* 170*/ 0x3de7f022L, 0xbded46d3L, 0x11b585c5L, 0x706ac430L, 0xd5052d0cL, 
/* 175*/ 0x58ae9864L, 0x024e3f5fL, 0xed0f1bf8L, 0x10f95546L, 0x9626e554L, 
/* 180*/ 0x87aef549L, 0xfc8b8e0fL, 0xefc5a8d0L, 0x77865d93L, 0xafd6c672L, 
/* 185*/ 0x9fcefc76L, 0x4168f7b8L, 0xdcbde131L, 0x5be5b30aL, 0xc6e9853cL, 
/* 190*/ 0x46d371e0L, 0xd4cb701fL, 0x99cabae1L, 0x8fdb2941L, 0xce14f677L, 
/* 195*/ 0x6fa02a5bL, 0x6b78cd18L, 0xec94d9b6L, 0xe93d864dL, 0x8d5defe8L, 
/* 200*/ 0xd0fceb9eL, 0xdc34a479L, 0x982d3273L, 0x4fd1bfc3L, 0xd9481473L, 
/* 205*/ 0x5fab8a8cL, 0xeae4f907L, 0x842c9b0dL, 0x647b69a7L, 0x65ea7beeL, 
/* 210*/ 0xcf83dbdbL, 0x6c5e9297L, 0x8375c92bL, 0x1ff07890L, 0x38e9b90fL, 
/* 215*/ 0xe758a470L, 0x355734feL, 0x5cee90a1L, 0x3426b181L, 0xe629c2a9L, 
/* 220*/ 0x8bffca20L, 0x2ca2b300L, 0xc33ac553L, 0x88d1fb30L, 0x637f5ba1L, 
/* 225*/ 0x803ef1b0L, 0xf526f484L, 0xbd404f17L, 0xefc60872L, 0x86915bceL, 
/* 230*/ 0xbbd92f04L, 0x7597ae4dL, 0xefe5d0a2L, 0x10dbb02cL, 0x036375d4L, 
/* 235*/ 0xd0c518c2L, 0x81eba411L, 0x3ded30d9L, 0xefc4d5f2L, 0xcfba9ea7L, 
/* 240*/ 0xb7a892efL, 0xeec5cbd5L, 0x6f0d5270L, 0x41873fdbL, 0x7f4c9c0dL, 
/* 245*/ 0x32766220L, 0x710dd94eL, 0x572aeb5eL, 0xdcc7a18aL, 0x190d24dbL, 
/* 250*/ 0x17e47c6aL, 0xff95a320L, 0xcb0ac156L, 0x835bf1d5L, 0x50922ad6L, 
/* 255*/ 0x3bd78552L
    /* End   of S Box 0  */  },


 {  /* Start of S Box 1  */

/*   0*/ 0x4cff6e5bL, 0x104e56cbL, 0x472d5fe1L, 0x2dd9960aL, 0xf1bf8984L, 
/*   5*/ 0x1e2c63acL, 0xc15d94bdL, 0x69af4617L, 0x416fd815L, 0xa8eaa5e4L, 
/*  10*/ 0xe96dfdf2L, 0x51551a9cL, 0x3ff05b0eL, 0xee890c96L, 0xbc6e7a90L, 
/*  15*/ 0xe6fcf269L, 0xd860e25fL, 0xd01886afL, 0x2b4f2ca5L, 0x26631fafL, 
/*  20*/ 0x1eb2ae09L, 0x5f772511L, 0x3710e103L, 0xf3cb405dL, 0xf0e38e2bL, 
/*  25*/ 0x8ac6f8ebL, 0xefb2ecd9L, 0x7c02a553L, 0x8e0482a5L, 0x5106df2dL, 
/*  30*/ 0x4443fa07L, 0x923a2fc1L, 0xb806bb87L, 0xc516ebb7L, 0x44b53caeL, 
/*  35*/ 0x6332cc98L, 0x7fe8f7d2L, 0xe5162bbaL, 0xe118839cL, 0xc12a8ec6L, 
/*  40*/ 0xf2bb6885L, 0xa1f67f25L, 0x2a4a1ef3L, 0xdbf3745dL, 0x015d0e90L, 
/*  45*/ 0x09b7f7e8L, 0x1f6dbec3L, 0x82bb8f5dL, 0xcde0b703L, 0x0d689413L, 
/*  50*/ 0xa16081eaL, 0xe454bdb4L, 0x246395dfL, 0xaef964a7L, 0xdf53697aL, 
/*  55*/ 0xe3ce1074L, 0x28b79713L, 0xfb6a49a3L, 0xa9168552L, 0x7e3787acL, 
/*  60*/ 0xd8fabdbfL, 0xe4bc53f7L, 0x2fcab6b2L, 0xc671232cL, 0x151ef7b3L, 
/*  65*/ 0x8afe80b4L, 0x325e1a6bL, 0xa9abe315L, 0x0e126620L, 0xbc00d2d8L, 
/*  70*/ 0x01d2838bL, 0x39b5d666L, 0x9306f9f5L, 0x9a035855L, 0x6c2730f4L, 
/*  75*/ 0x65a0df2fL, 0xd4cba022L, 0x14f5f24aL, 0x636bf2e6L, 0x3e7b0b40L, 
/*  80*/ 0xb1708cb7L, 0x3ab8b198L, 0x1780e72fL, 0xa2366ccaL, 0x3b158cb5L, 
/*  85*/ 0x0d6b944eL, 0x6696e1d1L, 0xc3d1d1abL, 0x518aa00bL, 0x6cffab5bL, 
/*  90*/ 0x627b2febL, 0x805c7ae6L, 0x13e0e8c9L, 0x7762c6d2L, 0xfb41715dL, 
/*  95*/ 0xeab83798L, 0x812644ffL, 0x3fc615b0L, 0x3ff7f827L, 0xef0419a2L, 
/* 100*/ 0x9c4cd57eL, 0x830a99f7L, 0x108d836aL, 0x91301f15L, 0x43428a65L, 
/* 105*/ 0x832f2196L, 0xad035205L, 0xef4d49f0L, 0xa63953b4L, 0x2f23eeadL, 
/* 110*/ 0xc66a3508L, 0xda4a9724L, 0x960f516bL, 0x6818ce0cL, 0x9ca14d64L, 
/* 115*/ 0x60170acfL, 0x31b7728bL, 0x5cddc3d4L, 0x0ec86938L, 0xa3d491c3L, 
/* 120*/ 0x895eb8f3L, 0xed83fc14L, 0x1cd0c964L, 0x82725c3fL, 0x6ed513d3L, 
/* 125*/ 0x1b2849acL, 0xd6c73df8L, 0x0e0f3b03L, 0xfe3d912bL, 0xe49ebbadL, 
/* 130*/ 0x3d9fd6e4L, 0x256d3f20L, 0x2b7544ccL, 0x6af44105L, 0x30488349L, 
/* 135*/ 0xf9bc67c5L, 0xf49e1bd5L, 0x7c3b0bd6L, 0xdfe07406L, 0x69faa3b2L, 
/* 140*/ 0x69a60646L, 0x3a51e9ffL, 0x2a69792bL, 0x76091417L, 0x8a9f251fL, 
/* 145*/ 0xa568eb81L, 0x12c2a3a9L, 0x3e08b8d5L, 0x48686951L, 0xab50027aL, 
/* 150*/ 0xa50be19fL, 0x83e761faL, 0xa222c1ebL, 0x5e275dccL, 0xd53463edL, 
/* 155*/ 0x84a74e78L, 0xb8bb4dfdL, 0xaedfbd86L, 0xb24ef993L, 0x2246406fL, 
/* 160*/ 0x5b35ee57L, 0x997640a9L, 0x3a38b4a1L, 0x7bd765bdL, 0xa9afb31aL, 
/* 165*/ 0x31ef0824L, 0x5f028228L, 0x5147af64L, 0xa4e9ab45L, 0x7557d407L, 
/* 170*/ 0x10cd9607L, 0xe3971d83L, 0x3b14b9d8L, 0x5590d452L, 0x8e67bd4eL, 
/* 175*/ 0x12c8a0faL, 0x7f2ffac3L, 0xd2b9f905L, 0x87e209eeL, 0xfce957daL, 
/* 180*/ 0x5f1a5027L, 0xfac23111L, 0x4d4e68f6L, 0x63ea2122L, 0xdaf5dae2L, 
/* 185*/ 0xcfbbaf85L, 0x9f99fc65L, 0x86cc21c2L, 0xf3a17807L, 0x31853061L, 
/* 190*/ 0x9dc5b53eL, 0x568e44daL, 0xc74d3b83L, 0x4e4fe595L, 0x28d1816eL, 
/* 195*/ 0xb1308c4bL, 0x38d92168L, 0x08e9bf32L, 0x6fcd8207L, 0xc9c2f813L, 
/* 200*/ 0x45353cb4L, 0x6e63bd47L, 0x52a9a708L, 0x6d347844L, 0x0e826b6aL, 
/* 205*/ 0x60cedfa4L, 0xd156f161L, 0xce972ceeL, 0x63becf77L, 0x0f19167aL, 
/* 210*/ 0x0d035e23L, 0xbacaf5efL, 0x55cc47fdL, 0x594471a7L, 0xd480e05cL, 
/* 215*/ 0x53eef249L, 0x03b9e3daL, 0x305ff04dL, 0x59fe96eeL, 0x98e1131bL, 
/* 220*/ 0x4d96a310L, 0xc44ba33bL, 0x693b71d9L, 0x7ad55835L, 0x345487bfL, 
/* 225*/ 0x03177b92L, 0x25696f2bL, 0xf7a9b2c8L, 0xc6f290b5L, 0xdfd37650L, 
/* 230*/ 0x8e8882e6L, 0x214d30b3L, 0xf581cd24L, 0x577f8677L, 0x9376c909L, 
/* 235*/ 0xf8e2e216L, 0xd0ff1efbL, 0x7b0ccb07L, 0x35553484L, 0x6a56b8d1L, 
/* 240*/ 0x484e943bL, 0x3c6923feL, 0x8214b478L, 0x79bba3f5L, 0x6c7d3dc2L, 
/* 245*/ 0xa8b6a04eL, 0x7cc368b3L, 0x33f1b271L, 0x2c8dfbc2L, 0xb1e351f6L, 
/* 250*/ 0x02423067L, 0x9b16f555L, 0x988cde2aL, 0x67f12616L, 0x44b23c74L, 
/* 255*/ 0x9e1c5da1L
    /* End   of S Box 1  */  },


 {  /* Start of S Box 2  */

/*   0*/ 0x0b6f1a86L, 0xa5d481dcL, 0xba309ee9L, 0xcd13f03eL, 0x5ffe295cL, 
/*   5*/ 0x0f84b9f5L, 0x50433378L, 0xf3bf4687L, 0x578764b4L, 0x0f3c2e7fL, 
/*  10*/ 0xbc401588L, 0xdd64ca52L, 0x0508de7dL, 0xc5cec18aL, 0xcc46250aL, 
/*  15*/ 0x6df28b8eL, 0x697374a7L, 0x3f5991f7L, 0x822552fdL, 0xb38a693cL, 
/*  20*/ 0x81e75853L, 0x6fed9ee5L, 0xfd1edc51L, 0xbdfb856aL, 0x5f345970L, 
/*  25*/ 0x445bd844L, 0x1ee07437L, 0x7d75eefaL, 0xd28a971eL, 0xdec13f14L, 
/*  30*/ 0xf3ab598eL, 0xd2d8640bL, 0x0aca121dL, 0x1e21d456L, 0x8e6f5b46L, 
/*  35*/ 0xfc35278dL, 0xf803bb9eL, 0x037bb619L, 0xce1daa8fL, 0xcb7b1871L, 
/*  40*/ 0x9a359180L, 0xbdcdb54dL, 0xc4c41739L, 0x40ca36e6L, 0xe251a4f3L, 
/*  45*/ 0x1cf9f2e2L, 0x6e54c055L, 0x8af281ccL, 0xe065e4c7L, 0x212e6bf9L, 
/*  50*/ 0xceeda7e2L, 0x79241913L, 0xa263621dL, 0xeb5c1281L, 0xe360bce0L, 
/*  55*/ 0x1d3fdfdbL, 0x0a6a0dd4L, 0x6a64e78aL, 0xaedbfd60L, 0x6753c205L, 
/*  60*/ 0x375be51cL, 0x9e74f8f5L, 0x2d417c50L, 0x7650f2b0L, 0x09350ab5L, 
/*  65*/ 0x777e37d0L, 0x52af28b2L, 0x2a574fddL, 0x91074dd0L, 0x0662a33dL, 
/*  70*/ 0x3cf60196L, 0x9437da7aL, 0xcdd4cd6cL, 0x5a5e5c0bL, 0xdc3718daL, 
/*  75*/ 0xc2209179L, 0xcf997a69L, 0x5424324bL, 0x10716c90L, 0x96f297f9L, 
/*  80*/ 0x674854e7L, 0x02f3460bL, 0x1aa5edd7L, 0x2fcec9eaL, 0xc3f07cd7L, 
/*  85*/ 0x76cb872dL, 0xd9c19b7fL, 0x6e73284dL, 0xc581c138L, 0x8f7d05c0L, 
/*  90*/ 0x3ed77698L, 0x5231b521L, 0x8c1b430aL, 0x5d27b1d5L, 0x57d69f23L, 
/*  95*/ 0x0ad87f76L, 0x089ff25dL, 0xd1cb996bL, 0x26dee52fL, 0x6979773cL, 
/* 100*/ 0x291cdf12L, 0x1a59af51L, 0xaac0689cL, 0x7cf3ab63L, 0x0082f947L, 
/* 105*/ 0x08eff3caL, 0xd4bb198bL, 0x35860d0cL, 0x9ce240efL, 0x9b5f63a3L, 
/* 110*/ 0xc28f07ebL, 0xb3f2ac26L, 0xed3ac507L, 0xf4c8210eL, 0x665c22bcL, 
/* 115*/ 0xd66869b2L, 0xd47c8691L, 0xf13a0ccaL, 0xbf137a0eL, 0xbeb762beL, 
/* 120*/ 0x80b8759bL, 0xb4861407L, 0xcec3f0b1L, 0x5c1f993cL, 0xe1ec9107L, 
/* 125*/ 0x2ddb69b5L, 0x817cb2e6L, 0x9f500d2bL, 0x070aebf5L, 0x4a19ece5L, 
/* 130*/ 0xfa1ea29cL, 0x979bae8bL, 0xc2117143L, 0x1d40ac86L, 0x18aac0a3L, 
/* 135*/ 0x45bf7d5dL, 0x43212523L, 0xa5708988L, 0xec2e1a3cL, 0xa7ec79a0L, 
/* 140*/ 0x792a1664L, 0xe28aa41bL, 0x74aca235L, 0xcff2a254L, 0x641d4527L, 
/* 145*/ 0xd59dfb00L, 0xb21467a0L, 0x9c021889L, 0xf509904aL, 0x7da97076L, 
/* 150*/ 0xa574598dL, 0x1ffbbc3fL, 0x4bde29efL, 0xda9f335dL, 0x5dce79eaL, 
/* 155*/ 0x46fd8d47L, 0x46adef05L, 0xec8e22a6L, 0xbb01d5b9L, 0x33d89bd0L, 
/* 160*/ 0x0664d38dL, 0xa4664f6fL, 0xce4e60f9L, 0xd6bdc6daL, 0x6b250485L, 
/* 165*/ 0x213799aaL, 0x867327baL, 0x2d7b3f46L, 0x86df51ffL, 0x43012056L, 
/* 170*/ 0xf3a22bedL, 0x2a42d533L, 0x5673edeaL, 0x2ab5e474L, 0x26ba4d80L, 
/* 175*/ 0xdcf2b891L, 0xeb00b537L, 0xb662d602L, 0x0ecbac95L, 0x43acc860L, 
/* 180*/ 0x1685ab04L, 0x0818f512L, 0x9bc6381bL, 0x6f3ff6a1L, 0x0605de43L, 
/* 185*/ 0xffa85193L, 0xedba0213L, 0x41db7062L, 0xab7d3e03L, 0xac31eb86L, 
/* 190*/ 0xd5a7f98cL, 0xc8511886L, 0xf5dfcb24L, 0x1db3a1eaL, 0x828d2d66L, 
/* 195*/ 0x04dffe2aL, 0x042a96c7L, 0x242e95ceL, 0xf45d8ec1L, 0xf547004fL, 
/* 200*/ 0xc97e9edbL, 0xf092c715L, 0x0b162d8dL, 0x9ca840c6L, 0x33bbc350L, 
/* 205*/ 0x71e015dcL, 0xd8d8e8cbL, 0xf8f3bdceL, 0x52e22556L, 0xa837a115L, 
/* 210*/ 0x5a83e18aL, 0x09466837L, 0x3712b5ceL, 0x84877abfL, 0x812718aaL, 
/* 215*/ 0xc0834f12L, 0xc12b82a7L, 0x25b160daL, 0x7db58b4cL, 0x3bb9547eL, 
/* 220*/ 0x003e8cf1L, 0x7be49366L, 0x0f3c1c5eL, 0x5cd9a64bL, 0xf439b3ccL, 
/* 225*/ 0x7700f474L, 0x56bdead2L, 0x32f11589L, 0xad3e2809L, 0x271592e3L, 
/* 230*/ 0x6226e5c8L, 0xce03c239L, 0x0c2dcab7L, 0x9e245dd3L, 0x13992e3eL, 
/* 235*/ 0x1f0ebc59L, 0x100499d6L, 0xb91b5634L, 0x8ae58316L, 0x04f3c3fcL, 
/* 240*/ 0xd9d59576L, 0x890c8c17L, 0xa63a276fL, 0xb0e0170fL, 0x589fcf88L, 
/* 245*/ 0x1ff7ee5bL, 0x7779f739L, 0x10c79993L, 0x8b52360bL, 0x4aca8f10L, 
/* 250*/ 0xfda10465L, 0x26974889L, 0x640edaffL, 0x3b975c56L, 0x39d23f11L, 
/* 255*/ 0xf15124f0L
    /* End   of S Box 2  */  },


 {  /* Start of S Box 3  */

/*   0*/ 0xdad0d6a0L, 0x496bbdecL, 0x2e43ecd1L, 0x6d4d5962L, 0xbd3ec934L, 
/*   5*/ 0xf1fb0f3dL, 0xff3ae232L, 0x7cde47f8L, 0x5daee153L, 0x677ea819L, 
/*  10*/ 0x7f233e0eL, 0x5a628a18L, 0xcc1050ecL, 0xac13766fL, 0xcd1ec065L, 
/*  15*/ 0xf5f804a3L, 0xf9950600L, 0xaeaa9b4eL, 0xd91c9945L, 0x5f90c4c8L, 
/*  20*/ 0xe40cf1adL, 0x7f4306b9L, 0xb30cb7a0L, 0x773bda78L, 0xae8533d5L, 
/*  25*/ 0xfeefa89dL, 0x4c0e0c95L, 0x6dd71791L, 0x2600bb77L, 0x4b8d9f0cL, 
/*  30*/ 0xa313a804L, 0x1176a945L, 0x6c9e7aa3L, 0x572dcdf5L, 0xc81989fdL, 
/*  35*/ 0x84288273L, 0x601d7e6aL, 0x21df4168L, 0xbc22b161L, 0xc5db923bL, 
/*  40*/ 0x23afc99bL, 0xc984fc65L, 0x5d3d1f6fL, 0xb481f76eL, 0xb3444a56L, 
/*  45*/ 0x2f3bfcddL, 0xcd4bc3e7L, 0x7239932aL, 0x03da119bL, 0x44f433dfL, 
/*  50*/ 0xfb6abdeaL, 0xfef37561L, 0x10733f5bL, 0x27bfc06bL, 0xf87cfe66L, 
/*  55*/ 0x48a09d33L, 0xfb0e8395L, 0xd86d8461L, 0xa291756dL, 0x507e0c7eL, 
/*  60*/ 0x95bb2d69L, 0x473d9df2L, 0x2bc722ffL, 0x263fb044L, 0xfd5b0db7L, 
/*  65*/ 0x75ffed0dL, 0x63e0360aL, 0xbbf3ab94L, 0x130d2480L, 0x61c38392L, 
/*  70*/ 0x781b7fa0L, 0x0ec8ed7eL, 0xf8b191d3L, 0x1b9a50a1L, 0x3c480fb0L, 
/*  75*/ 0x2f9054c3L, 0xab6744b0L, 0x9363724bL, 0xce77d55aL, 0x0f7a12a2L, 
/*  80*/ 0x1c103d17L, 0xda3edb6fL, 0x1eb9e27eL, 0xac46260bL, 0x4bdb6df9L, 
/*  85*/ 0xef1b7a0dL, 0x3cfd351dL, 0x082560feL, 0x4998d264L, 0xa2fb6035L, 
/*  90*/ 0x0933de46L, 0x3305f15cL, 0x04579e4aL, 0x33dd9be8L, 0xa47bbdf9L, 
/*  95*/ 0x2bf8c843L, 0x8f1991bbL, 0x83c10d15L, 0x0db6d227L, 0xd2ded5b5L, 
/* 100*/ 0xc7ece9a5L, 0x91a7b5ccL, 0x34033edfL, 0x57c538b2L, 0xcdb2682aL, 
/* 105*/ 0x7d90b4feL, 0x1a52e011L, 0x8abfc128L, 0x928b3d19L, 0x179bf8b9L, 
/* 110*/ 0xceb4d8cdL, 0x8caba129L, 0x25554993L, 0x708873ffL, 0x30070703L, 
/* 115*/ 0x5ba9c7a4L, 0x77329aa6L, 0x978734bfL, 0x706d7bd4L, 0xd9aa33b9L, 
/* 120*/ 0x96113224L, 0x8c894c0aL, 0x6fc6361fL, 0x26ace639L, 0x74f2103cL, 
/* 125*/ 0x3f8d9adeL, 0x2c2037e4L, 0x30a1df43L, 0x10d634cfL, 0xa1832d2dL, 
/* 130*/ 0xa79d7f34L, 0x09b90ed7L, 0x7acc9fdbL, 0xd09bf8f6L, 0xf1fc0d0dL, 
/* 135*/ 0x90c273f5L, 0xa3b43062L, 0xdfa6184aL, 0xf86dc061L, 0xf5de3e8dL, 
/* 140*/ 0x8aae2783L, 0x8bb37f27L, 0xcee0db4fL, 0x18ec30a0L, 0x3f9b542eL, 
/* 145*/ 0x06d21b8fL, 0x52562ba8L, 0xfa0c784dL, 0xb29ac844L, 0x5ee3ff62L, 
/* 150*/ 0xb5dec28bL, 0xaa1f0674L, 0xe39b82e4L, 0x560728deL, 0xc6589ff8L, 
/* 155*/ 0x0843cb16L, 0xe39e821eL, 0x2b3d88c5L, 0xa4d4b2dfL, 0x356ad642L, 
/* 160*/ 0xa193c8c2L, 0xbe554d35L, 0x42631b50L, 0x208437f8L, 0x2eab45f1L, 
/* 165*/ 0x108f3a21L, 0xbdf4cb4cL, 0xe9bfce28L, 0x78b517baL, 0x20bc6c96L, 
/* 170*/ 0xd787b1b2L, 0x50edace3L, 0x71c210edL, 0x0febe596L, 0xcf1dddb2L, 
/* 175*/ 0x952dcf27L, 0x48e060aaL, 0xab1ca410L, 0x75a4503dL, 0xa95f29e6L, 
/* 180*/ 0xedf105e2L, 0x065fb914L, 0xf94e0841L, 0x6b94da20L, 0x3114d1b4L, 
/* 185*/ 0x3f95f4a2L, 0x2cea07c0L, 0xfbdab0f3L, 0x5339f3f0L, 0x27dd86abL, 
/* 190*/ 0x2d894ddaL, 0x4a23ed41L, 0x33615cc6L, 0xdc275e3eL, 0xec3ac86dL, 
/* 195*/ 0x566f5019L, 0xd18bfa27L, 0x40637c5bL, 0x79ed8a7bL, 0x21bc196bL, 
/* 200*/ 0x4db7eff1L, 0x82b2c0e2L, 0xb5929213L, 0xcb0c1948L, 0x68e51a57L, 
/* 205*/ 0x73136b04L, 0xcf49e035L, 0x225e5eafL, 0x51268b36L, 0x41664ca0L, 
/* 210*/ 0x970374d1L, 0x48b2da80L, 0x1959339fL, 0xcecb73c6L, 0x3ebf4ff8L, 
/* 215*/ 0x3c199debL, 0x8e9e3173L, 0x0923d076L, 0x827d60a9L, 0xde71a5d0L, 
/* 220*/ 0xc2d565e1L, 0x138d8491L, 0xa54dc7c4L, 0x4fdcf440L, 0xc42eefdaL, 
/* 225*/ 0xeae97e46L, 0x8600657aL, 0x7d4a893aL, 0x846ab04cL, 0x8057ae85L, 
/* 230*/ 0x36d548b9L, 0x7ab964aeL, 0x13b8b739L, 0xd4c8243eL, 0x93ac7263L, 
/* 235*/ 0x362b76adL, 0x500904b0L, 0xf63be172L, 0xcf76e2a8L, 0xaf9fde26L, 
/* 240*/ 0x6b6b97b2L, 0xd7b0e430L, 0xb9519966L, 0xf7158c29L, 0x44c0613dL, 
/* 245*/ 0x76272d78L, 0x722f96afL, 0xfd8e60a6L, 0xdb178043L, 0xe3a1bc4bL, 
/* 250*/ 0xf90fc972L, 0xc1189abeL, 0x3180e6c3L, 0x1e3d8287L, 0x2df242cfL, 
/* 255*/ 0x53950b4fL
    /* End   of S Box 3  */  },


 {  /* Start of S Box 4  */

/*   0*/ 0x9a3192caL, 0xdef1d9fdL, 0x91563bd9L, 0x0d87a385L, 0x1b7e581cL, 
/*   5*/ 0xe3535586L, 0x8e2091edL, 0x06ee4768L, 0x63c57ef2L, 0xcfc011a3L, 
/*  10*/ 0x42f65794L, 0xd6604acfL, 0x8339d36bL, 0x82583b53L, 0xdde67bcfL, 
/*  15*/ 0x7d0e8cc8L, 0x8aa79768L, 0x1dfba5a6L, 0x30f2df9dL, 0xfba72e65L, 
/*  20*/ 0x5831abf7L, 0x7fa97f8dL, 0x6a0a920eL, 0x316b1f85L, 0xfdd60e2aL, 
/*  25*/ 0xb86387f6L, 0x7b3ca5f3L, 0x5d3a5f48L, 0x7a96c0e0L, 0xb848fff3L, 
/*  30*/ 0x537a068aL, 0x5115ff9fL, 0xbe51d139L, 0x9038b693L, 0x12c3b795L, 
/*  35*/ 0x1d1bdd78L, 0xd9383126L, 0x5f34dcb7L, 0x9927c753L, 0xbf2c1be6L, 
/*  40*/ 0xcb2ae1a6L, 0xd55b327dL, 0xf7a72795L, 0x2948b9f6L, 0x9537f0b9L, 
/*  45*/ 0x337df7d7L, 0x2c32d57aL, 0x7a709599L, 0x254f5e5fL, 0x67ba0bb4L, 
/*  50*/ 0x29d8d3d2L, 0x82c3d1c0L, 0x9e730c89L, 0x63027e35L, 0x0c9930edL, 
/*  55*/ 0x72116c9aL, 0xddb20956L, 0x36762148L, 0xa766ed7bL, 0x398a46e7L, 
/*  60*/ 0xf30c55b6L, 0xe1e533ffL, 0x294de8adL, 0xc71f8fd8L, 0xd17200a9L, 
/*  65*/ 0x627f9429L, 0x83314352L, 0x3caf085cL, 0x96f20a30L, 0xbb2554f7L, 
/*  70*/ 0xa43fedbaL, 0x785ae073L, 0x238e6459L, 0xebd55457L, 0xac58e796L, 
/*  75*/ 0x8c10272dL, 0x96250d06L, 0xe3a1b24bL, 0x7b8d3f14L, 0x67e2ad5aL, 
/*  80*/ 0xd1e80547L, 0xa28960d2L, 0x11cde726L, 0x2ade833bL, 0xd3b55d1aL, 
/*  85*/ 0x577b7efdL, 0x9f29eecbL, 0xb3d7b89fL, 0xcd9ef481L, 0xc579caaaL, 
/*  90*/ 0xe48f25f4L, 0x14ea3c96L, 0x7d83fa8bL, 0x199276ebL, 0x0001dac0L, 
/*  95*/ 0x4c090021L, 0x05924f19L, 0x35c671cfL, 0xf4aecf2fL, 0x5b42324fL, 
/* 100*/ 0x54bde349L, 0x2806dc37L, 0xbe461311L, 0x3288b4f0L, 0x9be3d70dL, 
/* 105*/ 0xf2507532L, 0x500ab796L, 0xe0e88644L, 0x98242a54L, 0x83c67ecfL, 
/* 110*/ 0xcad9a9bfL, 0x6564b62cL, 0x7d80bc3eL, 0xfc48c6e1L, 0x0ab3eb6bL, 
/* 115*/ 0xc1ea3696L, 0x29f8aeacL, 0x3cd47da5L, 0x22b88caaL, 0xe48c05a4L, 
/* 120*/ 0xac7bffbdL, 0x537c64fdL, 0x11b87d7cL, 0xff3a2336L, 0xf7098f51L, 
/* 125*/ 0x413fbae7L, 0xd7d4bce2L, 0xc1f2906aL, 0x29b27e98L, 0x070d5f56L, 
/* 130*/ 0x640b4bebL, 0x6ad66d32L, 0x2277bd53L, 0x94e65367L, 0xd95e3977L, 
/* 135*/ 0xebc5898dL, 0xf2474ab1L, 0xf8eb970cL, 0x05bb7797L, 0x33c0f47bL, 
/* 140*/ 0x9a2237a2L, 0x33eb3934L, 0x1824035aL, 0x62d5cffdL, 0x19297426L, 
/* 145*/ 0x46062b0fL, 0x03a8ffafL, 0x5806e801L, 0x6f2a0f4eL, 0x203d6d6dL, 
/* 150*/ 0xb5372a89L, 0x263251a9L, 0x8c57eae8L, 0xe18f0d5fL, 0x4ee2b5f5L, 
/* 155*/ 0xca8a19e5L, 0x718f2427L, 0x6adcfdd4L, 0xaea8ae05L, 0x46fc21b3L, 
/* 160*/ 0x4dc3bd08L, 0xc9443cfcL, 0xd579d7a8L, 0x8a6a9715L, 0xe021966cL, 
/* 165*/ 0xf0d7cba7L, 0xe4656fdeL, 0xa4f35d1aL, 0x5a9bcd64L, 0x0e66b8e6L, 
/* 170*/ 0xca5d4797L, 0x96986392L, 0x9c2144ffL, 0xe410f5b8L, 0x776f7df4L, 
/* 175*/ 0x5f47d7beL, 0xb4b12b1eL, 0x90c5812dL, 0xfc9df3e4L, 0xff129b6dL, 
/* 180*/ 0xa56d50dfL, 0x14a66c15L, 0x47c7d867L, 0x67f8aebfL, 0x6c24e514L, 
/* 185*/ 0x6f82a7b1L, 0x7a1b0d7eL, 0xa6ea0094L, 0x0a06b9fcL, 0x928931d0L, 
/* 190*/ 0x757b8027L, 0xbce6b1fcL, 0x60e3ec78L, 0x9b9b1a82L, 0x46e65364L, 
/* 195*/ 0xa90ec208L, 0xadec6f76L, 0x6cb842d7L, 0xff7c8535L, 0x6e212297L, 
/* 200*/ 0xb2f03018L, 0x14e1dab0L, 0x7f0e0798L, 0xf960d1c9L, 0xad2f614dL, 
/* 205*/ 0x8435b03cL, 0xc6bbd79fL, 0x5cc9e08fL, 0x5059e205L, 0xdb94e63bL, 
/* 210*/ 0xe4730729L, 0x972e4dd8L, 0xeaafb161L, 0xf80f6cddL, 0xea567646L, 
/* 215*/ 0xa8aefab4L, 0x4c00d040L, 0xfe844003L, 0xa74545f6L, 0x8139f633L, 
/* 220*/ 0x848c5ec2L, 0xca2574ccL, 0x4b4e624aL, 0x31d04246L, 0x84041be7L, 
/* 225*/ 0x6ed2f728L, 0xc753ef21L, 0xc892fcebL, 0x6ba64880L, 0xd999ca17L, 
/* 230*/ 0x0974bb9bL, 0x176ff624L, 0x1a54b3ccL, 0x1b7cfb9aL, 0x23bfc799L, 
/* 235*/ 0x4d4740e1L, 0xaf1d7e9bL, 0x345a7ca0L, 0x15064139L, 0x5a3bf840L, 
/* 240*/ 0xfcf299fdL, 0x25534c59L, 0xdd680b6dL, 0x2e4ae043L, 0x20e102f3L, 
/* 245*/ 0xed686b95L, 0x7de52525L, 0xd95437c9L, 0x3becdb8bL, 0x8c97ea65L, 
/* 250*/ 0xe47e9d7fL, 0x5c89ede2L, 0x0ef2e3a7L, 0xe2c2b8c8L, 0x2202556dL, 
/* 255*/ 0xb6dad29fL
    /* End   of S Box 4  */  },


 {  /* Start of S Box 5  */

/*   0*/ 0x59a25ef4L, 0x6388040eL, 0x05697ad1L, 0xaeb10db9L, 0x79bdf8e4L, 
/*   5*/ 0xd5bbabcfL, 0x1d1641a7L, 0x800e57d9L, 0x79edfb81L, 0x27119a3dL, 
/*  10*/ 0x05d8801aL, 0x427ffa85L, 0x5a4156daL, 0x699df147L, 0xdecf1739L, 
/*  15*/ 0xf50405edL, 0x1ac929b0L, 0x8c4cb0feL, 0x97d916f5L, 0x87cd89f2L, 
/*  20*/ 0xcb665541L, 0x8f00e750L, 0x20087d5dL, 0xfa9b5492L, 0x4c27e87fL, 
/*  25*/ 0x62f7674fL, 0xa95b3d50L, 0x5e9d98efL, 0xbe1cd459L, 0x36035feaL, 
/*  30*/ 0x02d255f1L, 0x91c334d9L, 0x1f2538cfL, 0xe944af22L, 0x5c7de64dL, 
/*  35*/ 0xb50e386eL, 0x4152f5e2L, 0x7d986815L, 0x763dde36L, 0xb97ca5a0L, 
/*  40*/ 0x63a41aa1L, 0xe1117895L, 0x80112fcbL, 0x9e0f6a8eL, 0x662a961cL, 
/*  45*/ 0x46bef1c1L, 0x8b29e80cL, 0x62b79708L, 0x48b48c13L, 0x8b80d39aL, 
/*  50*/ 0x5655f9d9L, 0x17923c2fL, 0x1b73c9c7L, 0xa0652c1fL, 0x11a67353L, 
/*  55*/ 0xac822ae1L, 0xce668f17L, 0xa57fce2fL, 0xbc2b5579L, 0x21a68050L, 
/*  60*/ 0x526d9d03L, 0x9aadd8edL, 0x38b4af4bL, 0x77fe4e6cL, 0xc59803abL, 
/*  65*/ 0x60004a56L, 0x937151baL, 0xbd5a6413L, 0x29e8e1efL, 0x1676255cL, 
/*  70*/ 0xef636cc4L, 0xe3ebf377L, 0x5d5b28c0L, 0xac11570dL, 0x1c69de7bL, 
/*  75*/ 0xe990ea77L, 0x82f3d74dL, 0x23d0f24cL, 0x2893a9ceL, 0xd0693913L, 
/*  80*/ 0x87b0de77L, 0x89c4f646L, 0x15e2edceL, 0xa767e05cL, 0x6b904d4cL, 
/*  85*/ 0xc0cb61ddL, 0xf254886aL, 0x5e79f040L, 0x319515beL, 0xe7f7251fL, 
/*  90*/ 0xbfeb8ca2L, 0xf5be78c1L, 0xe6ce45ccL, 0xff4751ffL, 0x5da6f896L, 
/*  95*/ 0x6d2958ffL, 0x7c1bed86L, 0xe7cbe57aL, 0xdb86bc16L, 0xc4a790d8L, 
/* 100*/ 0xf18deeedL, 0xbf54e292L, 0x4989e943L, 0x1d5a414eL, 0x581346e0L, 
/* 105*/ 0x67113665L, 0x97a17e2cL, 0x35215a60L, 0x9ecd078fL, 0x0ff2f3d6L, 
/* 110*/ 0xc5fd7b91L, 0x4d1ccb2eL, 0xb5ab30daL, 0x780719e2L, 0xe46ed0b2L, 
/* 115*/ 0x363c9489L, 0xccaec2b2L, 0xe121a69bL, 0xd3f28e70L, 0x0f6fc69fL, 
/* 120*/ 0xa3d4bc56L, 0x2a7f9cffL, 0xb2bbb4daL, 0xb9c76043L, 0x8a1f0d86L, 
/* 125*/ 0x54e1daf1L, 0x728932d0L, 0x52536292L, 0x328fc852L, 0x5d87909eL, 
/* 130*/ 0x228a2883L, 0xdcf4cc8dL, 0xca12eadbL, 0x4732aed8L, 0xa2a076d1L, 
/* 135*/ 0x36c99f15L, 0x42ca65ffL, 0x211125cdL, 0x12fa2dccL, 0x81b2ca59L, 
/* 140*/ 0xaaa648c0L, 0xdc14f450L, 0x72683c64L, 0xbbcf5d39L, 0xf3a6832eL, 
/* 145*/ 0x774b4b8eL, 0xa3fab497L, 0xc60048c6L, 0x1ccb3637L, 0xf287eb59L, 
/* 150*/ 0xc4a19377L, 0xb156acefL, 0x250442edL, 0x6df7f3d0L, 0xc67cdb03L, 
/* 155*/ 0x8cd058b4L, 0x1e71c64fL, 0xa88b63f3L, 0xa77b8b2bL, 0x488e7c25L, 
/* 160*/ 0xe802923eL, 0xd4433bb2L, 0x699e83ffL, 0xe4410832L, 0xa2b8d7d8L, 
/* 165*/ 0xe0106b2eL, 0x1bd6f460L, 0x6037edfcL, 0x4c81731fL, 0xec100426L, 
/* 170*/ 0xad32dd7dL, 0xdc423a42L, 0xc67f88f2L, 0xb93605daL, 0x10c20e26L, 
/* 175*/ 0x1972ef44L, 0x2192e581L, 0x758f6e2aL, 0x6276a78cL, 0x46d5fcf3L, 
/* 180*/ 0x6cd8bbbdL, 0x12ec2027L, 0xa54fa98dL, 0x634d723eL, 0x9743e885L, 
/* 185*/ 0xaf7e5ab0L, 0xc94c022bL, 0x50e94025L, 0xa2c27ef9L, 0x0d24ecf5L, 
/* 190*/ 0xcc5dc475L, 0x3eb986b8L, 0xae757d19L, 0x5b0fd6d6L, 0xb093ff6cL, 
/* 195*/ 0xfb9e34e7L, 0x7a4dd3d6L, 0x89fd2864L, 0x74fc81ffL, 0x9aa63bc3L, 
/* 200*/ 0x3639923eL, 0xa710e38eL, 0x288a7c2dL, 0x28d3aa4bL, 0xd359b934L, 
/* 205*/ 0x95570654L, 0xbd3cdff9L, 0x8624716fL, 0x5f9d48e5L, 0x74c381d6L, 
/* 210*/ 0x32f38a70L, 0xd5aaa020L, 0xccf53f32L, 0x334265e5L, 0x87fdae94L, 
/* 215*/ 0x1434488dL, 0x19728f2cL, 0xd2f6b1a0L, 0xcc0c2a54L, 0x24f23796L, 
/* 220*/ 0x472337b2L, 0x61ce6507L, 0xe14f1ec0L, 0x23e4a04bL, 0x54e947f5L, 
/* 225*/ 0xd1cb710aL, 0xf7a76ac8L, 0x03ea60acL, 0x42e2cfc3L, 0x21dbe5aaL, 
/* 230*/ 0xed221f7dL, 0xc315899aL, 0x20f0a05eL, 0x5110c2f6L, 0xa3c22bceL, 
/* 235*/ 0x64641934L, 0xef22f975L, 0x727907eeL, 0x6a9791cbL, 0xf4d7037aL, 
/* 240*/ 0x9d889a48L, 0x73f6a472L, 0xf18f7e65L, 0x657f545dL, 0x1c03a4a8L, 
/* 245*/ 0x53a8aaa3L, 0x789cb3aaL, 0xb62a1eecL, 0x8bb215b4L, 0x157e1780L, 
/* 250*/ 0xdfdd518cL, 0xf70a3f07L, 0xdb75ff7cL, 0xc668ed09L, 0x1722670aL, 
/* 255*/ 0x191fbaeeL
    /* End   of S Box 5  */  },


 {  /* Start of S Box 6  */

/*   0*/ 0x28121a1eL, 0xf71f301fL, 0x898cc9d9L, 0x4efb66edL, 0xd7fd98ccL, 
/*   5*/ 0xc622e118L, 0xacfdf062L, 0x091d5839L, 0x7f148820L, 0x8e6313c8L, 
/*  10*/ 0xc9bba8a0L, 0xce7dba4bL, 0x1059e949L, 0x40e2b63cL, 0xee97c294L, 
/*  15*/ 0x7c1a9e02L, 0xabdbbb18L, 0xfb8dca56L, 0xedbf4c4dL, 0x24d4d38eL, 
/*  20*/ 0x2e9b0e9bL, 0x9f764024L, 0xe60558abL, 0xb4db99a0L, 0xab77c3d4L, 
/*  25*/ 0x2c8c47a9L, 0xd789c6beL, 0x4e00d187L, 0x0291f9b2L, 0xa3cfbfd2L, 
/*  30*/ 0xb239b477L, 0xc1617913L, 0x61e89055L, 0x224f98c1L, 0x962714e5L, 
/*  35*/ 0x4ef19464L, 0xca6db8aeL, 0x9bfdf364L, 0x6442e518L, 0xa3cd2f5aL, 
/*  40*/ 0x0c2f32bcL, 0xfee8bfbdL, 0x2a9a37f1L, 0x02c62b06L, 0x471d3d7fL, 
/*  45*/ 0x59f0fcccL, 0xda10eb9eL, 0x5afda967L, 0x7b3ab9d7L, 0xae46ab7fL, 
/*  50*/ 0x83d31fd1L, 0xac61988dL, 0x99839605L, 0xecc8dae8L, 0x25c3b5d9L, 
/*  55*/ 0xd6f3f849L, 0xa00af5d7L, 0x13786b16L, 0xb1e0dd87L, 0x0ac1cac9L, 
/*  60*/ 0xb0cec560L, 0x34667deaL, 0x363a65e9L, 0x27dd0dffL, 0xbabf16adL, 
/*  65*/ 0x5d80f172L, 0xb4c26f01L, 0x4e06c1dbL, 0xacddc89fL, 0x60d8f5b0L, 
/*  70*/ 0x1b87dadfL, 0x4d7df67bL, 0x8839fc37L, 0x6d5d6ba3L, 0x7c7ab651L, 
/*  75*/ 0x4610adc1L, 0x6dc29194L, 0x621f325cL, 0xd5991389L, 0x38e1b4ccL, 
/*  80*/ 0x3c88b7a7L, 0x510e9ba9L, 0x19f6e276L, 0x24ef4e7cL, 0xf47b3e6eL, 
/*  85*/ 0x392b55bcL, 0x55802208L, 0xf82a48e2L, 0xb49c37dbL, 0x0a759f84L, 
/*  90*/ 0x8a47e35fL, 0xc693b30cL, 0x5ffaa00dL, 0xc50c4cf2L, 0xa93c066cL, 
/*  95*/ 0x8d39a0dcL, 0xf2858ce4L, 0x88c16924L, 0xc16daa1eL, 0x4e1cfe52L, 
/* 100*/ 0x9f5de871L, 0x35b2f80cL, 0xd3cccf85L, 0xe71cdd9cL, 0x1543b5c3L, 
/* 105*/ 0xdcd10899L, 0xdd5945a1L, 0x8a5a1e8cL, 0x9476f4baL, 0x7b2e89dcL, 
/* 110*/ 0xc1124c73L, 0x16d5c021L, 0x0cd6a466L, 0x04b77bd3L, 0xbe19b50aL, 
/* 115*/ 0xac7df37bL, 0x6e63d6c8L, 0x867edf80L, 0x944d9f46L, 0x1a52978bL, 
/* 120*/ 0xb93e78eeL, 0xf172b4e2L, 0x64aeea38L, 0x8265ad4fL, 0x0d268cbaL, 
/* 125*/ 0x56930a0aL, 0x2d3db7deL, 0xe3a533b9L, 0x4b5b012cL, 0xb4f1c1d6L, 
/* 130*/ 0xef09f43aL, 0x4e123bd9L, 0x71cd0862L, 0x0b8dfa58L, 0x8a02a33cL, 
/* 135*/ 0x81cca5bdL, 0x915d7f4eL, 0x4b56a48fL, 0x2f38d4f2L, 0xcea48f47L, 
/* 140*/ 0xbb2a58efL, 0x844ccf6cL, 0xcdab757eL, 0xf5b8eb86L, 0xcd24a235L, 
/* 145*/ 0xb7705b0dL, 0x443c889fL, 0x240aa87aL, 0xc95c7e31L, 0xd3d05954L, 
/* 150*/ 0xc40a0c75L, 0x3d7ae624L, 0xcec0bae2L, 0xe86ed850L, 0x3e06f100L, 
/* 155*/ 0x4e26a682L, 0xac526858L, 0xe73ac812L, 0x904e6741L, 0x4a00c796L, 
/* 160*/ 0x83318773L, 0xef322a88L, 0xfca44f47L, 0x4e276950L, 0x643e2844L, 
/* 165*/ 0xd0680ca4L, 0x424798f2L, 0x2c7c7cdeL, 0x2e6729caL, 0xbacb4075L, 
/* 170*/ 0x80176252L, 0x02fdf102L, 0xe1debc05L, 0x9d6b05fcL, 0xb8259e68L, 
/* 175*/ 0xd3acf6ebL, 0x9e72a0f5L, 0x6a383c37L, 0xe95f4b33L, 0xac886d79L, 
/* 180*/ 0x3344059aL, 0x2033e328L, 0x04c769a3L, 0x5fa146cdL, 0xc252ecf5L, 
/* 185*/ 0xdf6bfcceL, 0x176d08e9L, 0x0af89fc5L, 0x5a9e34f5L, 0x78d0872aL, 
/* 190*/ 0x144f18c3L, 0xa07c5a73L, 0xdc070dbbL, 0x1a63822aL, 0x1a4f9a53L, 
/* 195*/ 0x4e3d96d7L, 0x47ae3725L, 0xa5330fe0L, 0xf98c8da8L, 0xc61b43ffL, 
/* 200*/ 0xaa72e355L, 0x294ffd6bL, 0xd2f6e1a3L, 0x473772bdL, 0x0882002aL, 
/* 205*/ 0xa67a4c8cL, 0xb4aec763L, 0xb1800240L, 0x5ec1aeb4L, 0x1de12c61L, 
/* 210*/ 0x7f731dc7L, 0x24161378L, 0x9e3cad04L, 0x7d866efcL, 0x3385d5e2L, 
/* 215*/ 0x71d99565L, 0xd7e52ef9L, 0xc668213cL, 0xe1c41fb1L, 0xc7ca89f8L, 
/* 220*/ 0xf9ca10a3L, 0x09675532L, 0x9840b936L, 0x06e8fd50L, 0x14de8302L, 
/* 225*/ 0x45a4fadcL, 0x28fad570L, 0x4e33d35dL, 0x391e5717L, 0x7a1d013cL, 
/* 230*/ 0xb1c1726fL, 0x60cb2b10L, 0x379cadd0L, 0x98b49951L, 0x33e57003L, 
/* 235*/ 0x8b81e378L, 0x3e37645fL, 0xbf98921cL, 0xaf27f05dL, 0x9f731d95L, 
/* 240*/ 0x2f1f9c84L, 0xc0aa0c9bL, 0x14a6e05cL, 0xac94c877L, 0x0834456dL, 
/* 245*/ 0xcae9e8c0L, 0x73424210L, 0x93f1e4feL, 0xdb7760fcL, 0xbe5545aaL, 
/* 250*/ 0xca3b1589L, 0x838b723bL, 0xa8f7fc40L, 0xaa0e133aL, 0x0b426ab8L, 
/* 255*/ 0x6c43812dL
    /* End   of S Box 6  */  },


 {  /* Start of S Box 7  */

/*   0*/ 0xe883d638L, 0x8ca56c2fL, 0xfc9f18d0L, 0xee25b001L, 0x353c28a5L, 
/*   5*/ 0xb88a3761L, 0x4be3af2cL, 0x933d58aaL, 0x853c05cfL, 0xe6b59c62L, 
/*  10*/ 0x9c8ec126L, 0x4a8b7a01L, 0xd7726cb8L, 0x27267b20L, 0xef6f6d0eL, 
/*  15*/ 0x041f1727L, 0x3bfe4d70L, 0x5aded5adL, 0x44968395L, 0xb0ea3d1bL, 
/*  20*/ 0x92b0a8e5L, 0x9fdcb8f8L, 0xacf333f9L, 0x7e0beebdL, 0xfac89e29L, 
/*  25*/ 0xe61027f2L, 0x06a75e0cL, 0x4f62092eL, 0x55170d2bL, 0x209a1fc9L, 
/*  30*/ 0x729103fdL, 0x0100bf6cL, 0xc3acf7ebL, 0x7b5b816fL, 0xd0d1429dL, 
/*  35*/ 0xd6f3ff59L, 0x32876c7aL, 0xb9528eb3L, 0x4147fc0bL, 0xad1da915L, 
/*  40*/ 0xa4a96ac7L, 0x1aaff5d6L, 0xb4043f26L, 0x778eed9eL, 0x1801e3d2L, 
/*  45*/ 0x6c32f7b6L, 0x3907fd21L, 0x5234abd6L, 0x9eafe6abL, 0xc10c7265L, 
/*  50*/ 0xb04035d9L, 0x3031f4dcL, 0x17836333L, 0x282b88c2L, 0x3adf0850L, 
/*  55*/ 0x1164b7a0L, 0x91bd7b98L, 0x818208feL, 0xb6a54495L, 0xf3ed0433L, 
/*  60*/ 0x1e2e0dbcL, 0xed2e13e7L, 0x34b11b98L, 0xd8acdc83L, 0xaed5199fL, 
/*  65*/ 0x5b00b79fL, 0xc4037c59L, 0xcfb22da2L, 0x2fd2af4fL, 0xcb39c615L, 
/*  70*/ 0x57ab48e9L, 0xb80e0970L, 0xb306cfbeL, 0x3d986f59L, 0xec8aad37L, 
/*  75*/ 0xa3806f1bL, 0x59806aebL, 0xa24e825cL, 0x83af8d43L, 0xa1694075L, 
/*  80*/ 0xe1508fd6L, 0x2949201dL, 0x1c0ae81dL, 0xa177abadL, 0x8c562e80L, 
/*  85*/ 0xa27b48acL, 0xb8bbdcb6L, 0xa3dc8083L, 0x28a35808L, 0x2df3fae9L, 
/*  90*/ 0x56a33b1dL, 0xa778ff37L, 0xd7350c4eL, 0xabb126f5L, 0x06d12332L, 
/*  95*/ 0xbe59e8baL, 0x790e3a42L, 0x3ab6dddfL, 0xb845a716L, 0xb7716cebL, 
/* 100*/ 0x2c1ee215L, 0xcc010e67L, 0x6d0094c7L, 0xc2ef5aeaL, 0xd27325a5L, 
/* 105*/ 0x5192c9cdL, 0x14001c37L, 0xe093d2a8L, 0x8a1fe1f4L, 0xe7690ee2L, 
/* 110*/ 0xcd471e65L, 0xff8dd524L, 0x44f12802L, 0x8077ced5L, 0x88c49a52L, 
/* 115*/ 0x11be516eL, 0x0129eaddL, 0x2bdb1876L, 0x4698901cL, 0x35356876L, 
/* 120*/ 0xcf983577L, 0xc865dce5L, 0x06912195L, 0x5cf2fa4cL, 0x804c0bdfL, 
/* 125*/ 0x68452a13L, 0xd8f13cdcL, 0x85f605d1L, 0x54375bf5L, 0x1a7cf30fL, 
/* 130*/ 0x9c87c1d2L, 0xa03f9b34L, 0x296925eaL, 0xced855c9L, 0x6364e0a6L, 
/* 135*/ 0xedcfbb45L, 0xf1e08a9dL, 0x748c2341L, 0x3c768a37L, 0x1c954525L, 
/* 140*/ 0xcbae690eL, 0x3d758a88L, 0x17dfae88L, 0x4ea269c2L, 0xa7a2c23dL, 
/* 145*/ 0xe8a47b8dL, 0xf48e4c96L, 0x8205183eL, 0x86fca52bL, 0xa52ad750L, 
/* 150*/ 0xd4646473L, 0xc89e3169L, 0x667d12e6L, 0x64e6cde1L, 0xb69f171eL, 
/* 155*/ 0x007de451L, 0x49440a60L, 0x35e93e31L, 0x9a014477L, 0x5b921208L, 
/* 160*/ 0x3f617ca9L, 0xf921284fL, 0x80c9fb9eL, 0xa80ec97dL, 0x16b469bfL, 
/* 165*/ 0xcfb09d1bL, 0x79b83d84L, 0xf7a00bb0L, 0x005def84L, 0x98759cb5L, 
/* 170*/ 0x64fcf838L, 0x4998c8b2L, 0x0c3de017L, 0x7280161eL, 0x61773eaaL, 
/* 175*/ 0x9cc60e71L, 0xfa536b68L, 0x4fe21944L, 0x5048fedaL, 0xf24bcfffL, 
/* 180*/ 0xfbbf6078L, 0x2e7a972aL, 0x524039d9L, 0x5a061a4bL, 0xfd62f056L, 
/* 185*/ 0x0f58afddL, 0x569d0d96L, 0xc5f7ef56L, 0x025b09f2L, 0xf37c314fL, 
/* 190*/ 0x6c215c11L, 0x224f3f2fL, 0x0a8a9d5cL, 0xd9d74e7eL, 0x740b255bL, 
/* 195*/ 0x91cc08c6L, 0x130fac85L, 0xc188e57dL, 0x8f1c8962L, 0x02905c1bL, 
/* 200*/ 0x2fca447bL, 0xbb7ff639L, 0x9c725638L, 0x75ab3a3eL, 0x3dbc5720L, 
/* 205*/ 0xb8ac91b3L, 0xab1fbeccL, 0xfbfb9320L, 0x5d040494L, 0xa610b7fcL, 
/* 210*/ 0xccf3a01fL, 0x638286c0L, 0x70822bc5L, 0xa8c96703L, 0xe02c0d3fL, 
/* 215*/ 0xed6fe33eL, 0x9457ddc5L, 0xbbca81d9L, 0x069cf31eL, 0x7982da6bL, 
/* 220*/ 0xbb62f983L, 0xb000356cL, 0x3e4164bcL, 0xf8eb4b56L, 0xe5b3bf0fL, 
/* 225*/ 0xc89c74beL, 0x583e5017L, 0x898b370fL, 0x105aef5aL, 0xc25f2ddeL, 
/* 230*/ 0x8570d541L, 0x1c71bd86L, 0x4e27aa63L, 0xef6860adL, 0xb4f9c539L, 
/* 235*/ 0xa2adbdcbL, 0x7e4bde3aL, 0xfdb82d49L, 0xf5b74fefL, 0x491038cfL, 
/* 240*/ 0xb0a59dcfL, 0x1e4d65b4L, 0x38bd5353L, 0xe3c83c81L, 0xf556e723L, 
/* 245*/ 0x312927ddL, 0x7e08d196L, 0x8fc7cb11L, 0x3b4caa34L, 0x564b73c5L, 
/* 250*/ 0xb69aea97L, 0x2e0dc460L, 0x7479f815L, 0x7ea3497aL, 0xf0627d56L, 
/* 255*/ 0xcf88587cL
    /* End   of S Box 7  */  },


 {  /* Start of S Box 8  */

/*   0*/ 0xb7e49262L, 0x212c8730L, 0x60a257d8L, 0x8e6f1a34L, 0x937cc87dL, 
/*   5*/ 0xaae28caaL, 0xdada5fd7L, 0x1c4c581aL, 0x9b53926eL, 0x4e0715fcL, 
/*  10*/ 0x5f61eabcL, 0xc6892ac8L, 0xae8aef37L, 0x0e6b3005L, 0xff471869L, 
/*  15*/ 0x8c159f4cL, 0xcc10dec8L, 0xc92feff5L, 0xab7ccaedL, 0x5c0198a8L, 
/*  20*/ 0x05e5523fL, 0xaf3221ccL, 0x62f11e48L, 0x383b23dbL, 0x4a19787eL, 
/*  25*/ 0x9094065bL, 0x34d5f76aL, 0x3fc542d5L, 0xa99d1294L, 0x9d567fc1L, 
/*  30*/ 0x22f86264L, 0x41ae04a6L, 0x14705f71L, 0xb4567bfeL, 0x2a7b7045L, 
/*  35*/ 0x6fe65a4fL, 0xab922f36L, 0xe8b60a12L, 0x3e5d02edL, 0xa76e32cfL, 
/*  40*/ 0x4c1392c2L, 0x26753cfeL, 0x5d7e376cL, 0xeb45ae16L, 0xf9f48935L, 
/*  45*/ 0x7074f1b1L, 0x98fe00b3L, 0x4b7bbd35L, 0xb114136fL, 0xe4d24a4bL, 
/*  50*/ 0xddcd5bd1L, 0xb500403aL, 0x84933071L, 0x558f36acL, 0x4eec4ac6L, 
/*  55*/ 0x4bd57507L, 0x7361f159L, 0xe08ba5d5L, 0xba6acc92L, 0xdc094eacL, 
/*  60*/ 0x7d8f3409L, 0x96e6b8e4L, 0x4237d236L, 0x888c9a17L, 0x82fc1b91L, 
/*  65*/ 0x48816eccL, 0xd5548aa1L, 0x5f6e8a6aL, 0xb2c886ffL, 0x158b977aL, 
/*  70*/ 0x82c0b6f3L, 0x228f0c74L, 0xeee39325L, 0xfee463f0L, 0x5c9b850dL, 
/*  75*/ 0x10002265L, 0x345e2422L, 0xe18cc25cL, 0x20b5f7fdL, 0x19d0cb3dL, 
/*  80*/ 0xa7185806L, 0xf084b580L, 0x102eedc5L, 0x2e0008cdL, 0x14311fb2L, 
/*  85*/ 0x1adb3b8cL, 0x1be77654L, 0x4e7ed734L, 0xaca97935L, 0x4071555eL, 
/*  90*/ 0x31ff92cbL, 0x894c3a72L, 0x4061578fL, 0x80770108L, 0x52664108L, 
/*  95*/ 0xdf693188L, 0xff88d8b0L, 0xecbb4189L, 0x9f2d941dL, 0x30e5ca75L, 
/* 100*/ 0xc9eeeca8L, 0x435f24d2L, 0xe7436af9L, 0xada1e739L, 0x9fa39488L, 
/* 105*/ 0xc6528af1L, 0x5aa8d3bdL, 0x35cc96c4L, 0x80b8ce2fL, 0x639584f8L, 
/* 110*/ 0xc86cef47L, 0xd836ea26L, 0x9c2c9c9eL, 0x0c3710c6L, 0x527f7fa9L, 
/* 115*/ 0x870fc050L, 0xa3effee3L, 0xc028406cL, 0xf7d2a1e3L, 0x41183a61L, 
/* 120*/ 0xd6e1f200L, 0x906804d8L, 0xb79467e3L, 0x26803749L, 0x14537a04L, 
/* 125*/ 0x7a075a2cL, 0x73a5b1cbL, 0x1647d7f9L, 0x6d0495cfL, 0x70e63447L, 
/* 130*/ 0x5906ad89L, 0x116dfa8fL, 0xc1144362L, 0x8124a139L, 0x4bb62d00L, 
/* 135*/ 0x38c2b1edL, 0x407394dbL, 0xaec1b103L, 0x48c5306dL, 0x5a871b13L, 
/* 140*/ 0xdb22692cL, 0xd5ad5594L, 0x6113d792L, 0x979bf81fL, 0x7120d135L, 
/* 145*/ 0x28e98c0cL, 0x95c0009eL, 0xe00f78f3L, 0x338dec24L, 0x7674464bL, 
/* 150*/ 0xd3dddd61L, 0x53b18c9eL, 0x0f397bebL, 0xe05ea362L, 0x2e293d1bL, 
/* 155*/ 0xc2c33310L, 0xe735ac79L, 0x74889340L, 0x93d4209dL, 0x5d246d79L, 
/* 160*/ 0xda9051eeL, 0x04101705L, 0x14dfb7e6L, 0xf2e43a9aL, 0xd83aba2bL, 
/* 165*/ 0xbff83e91L, 0xa039d116L, 0xb3e49b92L, 0xf233953fL, 0x752fd805L, 
/* 170*/ 0x47d28e0dL, 0x8f438f61L, 0x278c141aL, 0x47b61630L, 0x09dacedcL, 
/* 175*/ 0x56f11608L, 0x673416dcL, 0x349cf742L, 0xd7219282L, 0x590e3085L, 
/* 180*/ 0xc22bcb66L, 0x3cc15b2bL, 0xb0c809ffL, 0x565beedaL, 0x2971f3c6L, 
/* 185*/ 0x4f4552ecL, 0xa4ce0343L, 0x7f072ff7L, 0xaa27cffeL, 0x6e18ec74L, 
/* 190*/ 0xb313906fL, 0xa40203eaL, 0x471c1e0eL, 0xa84b0ac3L, 0xdeb8c152L, 
/* 195*/ 0xe36c6aa5L, 0xe06010e4L, 0xedcdbb09L, 0x04ac841cL, 0x3e067547L, 
/* 200*/ 0xa3039692L, 0x4d9e0f07L, 0x45ffdcbeL, 0xa40e03b0L, 0x72f6be17L, 
/* 205*/ 0xc9cee7ebL, 0xa281b626L, 0x255624f1L, 0x5c386a73L, 0x404e5297L, 
/* 210*/ 0x19722366L, 0xb1fee818L, 0x41d9a997L, 0xe21d601bL, 0x9cc3348dL, 
/* 215*/ 0x59f43007L, 0x52c97c92L, 0x9f3bf165L, 0x2a53d87cL, 0x1c4a2bcdL, 
/* 220*/ 0x7e09e274L, 0x58a92697L, 0xd4420021L, 0xeaef995bL, 0xa598eb1dL, 
/* 225*/ 0x3c75ed90L, 0x8881daceL, 0xc4d3aac0L, 0xf786779dL, 0x2b914861L, 
/* 230*/ 0x681f3822L, 0xc9274ffcL, 0x55c396e5L, 0x250d3708L, 0x440c296eL, 
/* 235*/ 0xc9ca770fL, 0xcd505914L, 0x3bd7b887L, 0x4a48ae70L, 0xe4bc42f9L, 
/* 240*/ 0x414caf0bL, 0x6cf1cdddL, 0x4cd3c55aL, 0x1afda1abL, 0xd17788d8L, 
/* 245*/ 0x986a65fbL, 0x69be600cL, 0x6c9e9234L, 0x8b01f57dL, 0xef22a0efL, 
/* 250*/ 0xa1f8ae94L, 0xb98e1794L, 0x41eb04f9L, 0x52397fbbL, 0xe4818ff4L, 
/* 255*/ 0x21cd3fccL
    /* End   of S Box 8  */  },


 {  /* Start of S Box 9  */

/*   0*/ 0x76545e8cL, 0xb5b2b341L, 0xd3b5a6d0L, 0x2e997368L, 0xf1bb6855L, 
/*   5*/ 0xab59d2f3L, 0x69c00e91L, 0xa66c588bL, 0xa17b1f0dL, 0xa6598e86L, 
/*  10*/ 0x22330242L, 0x4398ea8eL, 0x649261a7L, 0xe4b0e5f9L, 0xf01fb3c3L, 
/*  15*/ 0x032b1861L, 0x5c226020L, 0x3770f95dL, 0xf2530035L, 0xf817f234L, 
/*  20*/ 0x681a0b89L, 0xbf989a80L, 0x28fffa96L, 0xf27b68e8L, 0xa96a43d3L, 
/*  25*/ 0x5a28e6a4L, 0x62f38fc8L, 0x3f388b7cL, 0xfd2336fdL, 0x1a11dfb8L, 
/*  30*/ 0xd160c1eaL, 0x815c4ae0L, 0x7633b607L, 0xfe62649cL, 0x64259fedL, 
/*  35*/ 0xf7d9a545L, 0x13bce2f2L, 0x061b9561L, 0x1b5219cfL, 0x91cfbc89L, 
/*  40*/ 0xe59ebbddL, 0x323c7216L, 0xf7f74092L, 0x500c60aeL, 0xcae73f88L, 
/*  45*/ 0x83b6fcabL, 0xe7e50245L, 0x43b2bfa4L, 0xd4894023L, 0x08981220L, 
/*  50*/ 0x0b4b71d9L, 0x4ad0ab99L, 0x02930dbeL, 0x91e2e476L, 0x53098d4cL, 
/*  55*/ 0x7546446fL, 0x6405671aL, 0x5e8453bcL, 0xbf2f34a0L, 0xc5248815L, 
/*  60*/ 0xdbe07c66L, 0x309e6de2L, 0x40be98d4L, 0x386b69abL, 0x76121e93L, 
/*  65*/ 0x461114e8L, 0xf59598f9L, 0xd01ae621L, 0x35bd6cafL, 0x70ec67dfL, 
/*  70*/ 0xcee4340dL, 0x9d111078L, 0x18b1679cL, 0xbe2067a6L, 0xccab7de2L, 
/*  75*/ 0x7d80e5cfL, 0x202cfd79L, 0x31cb025dL, 0xddbb51b7L, 0x725857e6L, 
/*  80*/ 0x5ce03036L, 0xc8cf4ae4L, 0x1333e26dL, 0xab8865feL, 0xac1c0fd4L, 
/*  85*/ 0x832b3f6cL, 0x8e1310f2L, 0xe8202fd5L, 0x10a09b51L, 0x63ffbfc3L, 
/*  90*/ 0x0c5bf978L, 0x5a2176bdL, 0xb9acb2cfL, 0x662cec0bL, 0xbf0c6fdfL, 
/*  95*/ 0xf0898966L, 0x76f1861eL, 0x8eb1b534L, 0x86158115L, 0xaa4a28feL, 
/* 100*/ 0x57bef64cL, 0xdabe3a4cL, 0x71864f3cL, 0x88736377L, 0x5cd3036bL, 
/* 105*/ 0x4b035b35L, 0x805faa42L, 0x8a055bd0L, 0x8661bb5aL, 0xdfc1190eL, 
/* 110*/ 0xc481b02aL, 0xb1feee29L, 0xd4471039L, 0x98f673b8L, 0x2c2b53f1L, 
/* 115*/ 0xfc402f42L, 0x469511f9L, 0x65747951L, 0xa82da3b9L, 0x6c0bfb5cL, 
/* 120*/ 0xdc4bbfa9L, 0x676b2cdbL, 0x5987ae41L, 0xff1d7346L, 0x9769f829L, 
/* 125*/ 0x8cb97a35L, 0x2e5a36c9L, 0xa7989820L, 0x76d0ee99L, 0xd660658fL, 
/* 130*/ 0x17857a21L, 0x838b69dbL, 0x79bf70e9L, 0x357f0caaL, 0x24185a6aL, 
/* 135*/ 0x83c6c775L, 0x90f6af2aL, 0xc7f630b5L, 0x5503d793L, 0xa879d0f0L, 
/* 140*/ 0xeca67a4bL, 0x8ed610b0L, 0xbb570facL, 0xe185866cL, 0x5baef03cL, 
/* 145*/ 0x591eac8bL, 0x3513d495L, 0x5e09d8a7L, 0xe01e142eL, 0x58cec447L, 
/* 150*/ 0xd337466fL, 0xdfd5d6d3L, 0x98f6d3e0L, 0x7bc698e3L, 0xa6b35329L, 
/* 155*/ 0x841971efL, 0x74263f92L, 0xb337096fL, 0x9ca81db3L, 0x6eb6b8ebL, 
/* 160*/ 0x75cf4624L, 0x1f0f16dbL, 0xa7f4633dL, 0x5cbb9bb7L, 0x9ab0fb97L, 
/* 165*/ 0xaf41cf18L, 0xd7aa65a8L, 0x7f282a74L, 0xd4294be9L, 0x53ea2445L, 
/* 170*/ 0x2ab714e3L, 0xb5fe5611L, 0x41eb482cL, 0x2ceb2662L, 0xa22d5e1eL, 
/* 175*/ 0x102b2e9eL, 0xd314d040L, 0x1945c45fL, 0x4e0a4529L, 0xafb1920cL, 
/* 180*/ 0x89961643L, 0x3a071e3dL, 0x0e41d915L, 0x52bfb259L, 0x5491f727L, 
/* 185*/ 0x7f32f5faL, 0xf2ff08f1L, 0x2a167f87L, 0x52e385fbL, 0xd9c48798L, 
/* 190*/ 0x0bf6e4bdL, 0x15d4d796L, 0x75aeaeafL, 0x67bfc617L, 0x38646c59L, 
/* 195*/ 0x36fbdc94L, 0xbcc17534L, 0x09029285L, 0x893c80d6L, 0x7a8b8e73L, 
/* 200*/ 0x184ce7b8L, 0xd0cd19d4L, 0xff6b4143L, 0xd262db32L, 0xa720060dL, 
/* 205*/ 0xdae13d03L, 0x9902ad80L, 0x5fb2c5d1L, 0x5b7bb043L, 0xe96dfd23L, 
/* 210*/ 0x57f2b6bdL, 0x007a5b60L, 0x232f1868L, 0x2c515922L, 0x395a6cdbL, 
/* 215*/ 0xc58a9dd0L, 0x1f3c2b7eL, 0x849d6102L, 0x4f2bbdc9L, 0xbf026c20L, 
/* 220*/ 0x30a0cb54L, 0x0f4216c2L, 0x7a43bba7L, 0xdde3e750L, 0x758d162aL, 
/* 225*/ 0xaf6e6762L, 0xc9d45566L, 0x0f3c1e71L, 0xdec2ffe1L, 0x73d364f3L, 
/* 230*/ 0x3ccd9b04L, 0x65ddd171L, 0x5b6f9378L, 0x6cb10d64L, 0xc41f7e93L, 
/* 235*/ 0xe0e64152L, 0x0d65c4ffL, 0x78f633b5L, 0x8fd80d02L, 0x8e585d14L, 
/* 240*/ 0xd3d2a056L, 0xa99425f6L, 0x6fea2852L, 0x512215c5L, 0xcda82a9dL, 
/* 245*/ 0x0f9aa308L, 0x6464ff81L, 0x49646957L, 0xdbd74fb5L, 0x8808de0aL, 
/* 250*/ 0x9c5772a1L, 0x540f6ac9L, 0x1e6d01cdL, 0x26dfa4fcL, 0xe9918291L, 
/* 255*/ 0x8401061bL
    /* End   of S Box 9  */  },


 {  /* Start of S Box 10  */

/*   0*/ 0x36c51aa6L, 0x4a49ef52L, 0x47c8f5d8L, 0xced3cd9cL, 0x50fb083dL, 
/*   5*/ 0x9db1284cL, 0xf7b6bd5cL, 0x207c59fbL, 0xa792acadL, 0x0e9b0710L, 
/*  10*/ 0xe5163bc8L, 0xcf96aa44L, 0x3bbaf416L, 0xcbf5abeeL, 0x00e76e3eL, 
/*  15*/ 0x8b219186L, 0xed44f288L, 0xa6b1f4a4L, 0x5939479cL, 0x853e4cc1L, 
/*  20*/ 0xdc4fb5d3L, 0xbefe0254L, 0xdefdd5e5L, 0xbcabadf6L, 0xf8bb2d28L, 
/*  25*/ 0x04bdc60dL, 0x91121726L, 0x209ac413L, 0x41a84b66L, 0x87dc3fa0L, 
/*  30*/ 0x81c81061L, 0xc1fb8f2aL, 0xd8071e9dL, 0x477d5d3bL, 0xaedfcd94L, 
/*  35*/ 0x90cc003aL, 0x8cd7a6ceL, 0x248020b0L, 0xf96730b2L, 0x9b1f3634L, 
/*  40*/ 0x7d18e3d8L, 0x4e03b93eL, 0x806148c8L, 0xc4c32127L, 0xabdad6ebL, 
/*  45*/ 0x96f8f7a5L, 0x45dc15d8L, 0x3b08b112L, 0xf7fe8df7L, 0x2b6eea06L, 
/*  50*/ 0x38c897d0L, 0xdeaf07e8L, 0x80a3daecL, 0xdd459250L, 0x6716cfc3L, 
/*  55*/ 0xafb702b6L, 0x46b9eddbL, 0xcd9df0a3L, 0xb4e4bcaeL, 0xbd40c28eL, 
/*  60*/ 0x3930a4b3L, 0xe95703dfL, 0x4e245e83L, 0xe94a283fL, 0x6a392184L, 
/*  65*/ 0x3392cb05L, 0x05e6a651L, 0x51b643e9L, 0xb8a3435fL, 0xcb4e3834L, 
/*  70*/ 0x0a18a218L, 0xf7a2138cL, 0x439e2b03L, 0x8f6b6b4cL, 0x2cbc54c8L, 
/*  75*/ 0xda00a819L, 0x1ceab7b0L, 0x71fa435dL, 0x8bc1cb72L, 0xebd0d29fL, 
/*  80*/ 0x01b80966L, 0x900ad057L, 0x1747e815L, 0x2810c21eL, 0x34f700f5L, 
/*  85*/ 0xfc8b224bL, 0xe04ec9a1L, 0x93d26787L, 0x94b7ac8eL, 0x857d1a38L, 
/*  90*/ 0xd7b74026L, 0x3bf5c1e8L, 0x22d81e00L, 0x4cd1c61fL, 0x0b918da5L, 
/*  95*/ 0x1099c133L, 0xfc7b257bL, 0x30b639eeL, 0x6dfc7e1dL, 0x23bf8688L, 
/* 100*/ 0xf48ef1e0L, 0x610c40a7L, 0x0bb9157eL, 0x6336f0c5L, 0x2904723eL, 
/* 105*/ 0xb0c41d69L, 0xc7f771c8L, 0xe03e2ffcL, 0x8c0aa985L, 0x4b0c9e14L, 
/* 110*/ 0xc0b6821cL, 0x8aa7f32cL, 0x1b7284d5L, 0x14a6c6b9L, 0xf6d64859L, 
/* 115*/ 0x62828d35L, 0xe85a250fL, 0x0bc1b247L, 0x6a77b48fL, 0x77edcc47L, 
/* 120*/ 0xe2a57c31L, 0x3e5e44deL, 0xfa8ae5aeL, 0xc9bab053L, 0x1a70775dL, 
/* 125*/ 0x9f6b9a4eL, 0xc80ebbc7L, 0x48f96a48L, 0x8ebc2863L, 0x3ddaa7b8L, 
/* 130*/ 0xc4f346d9L, 0xf5a8c936L, 0x206a9e71L, 0xf8ca582bL, 0x0c6a97d4L, 
/* 135*/ 0xdec9dd1eL, 0xf089b969L, 0xf02ccf77L, 0x62418dc8L, 0xe66b96eeL, 
/* 140*/ 0xfc2a8a5aL, 0x260feaccL, 0x059a38b6L, 0x3a7e14a8L, 0x363b1044L, 
/* 145*/ 0x8952bc0bL, 0xe565999dL, 0xbb03486bL, 0x9cbe4b18L, 0x29084232L, 
/* 150*/ 0xe3a0ae6dL, 0x6af92118L, 0x31a23be4L, 0xf74e7e64L, 0x2e5d7926L, 
/* 155*/ 0x4660bfbeL, 0x1218d1aaL, 0xf1e66e8eL, 0x867bf9e9L, 0x6048034cL, 
/* 160*/ 0x11fe3b5aL, 0x290f0591L, 0x3b0a2f95L, 0xb6920cd5L, 0x5d464c02L, 
/* 165*/ 0x9f99609eL, 0x0d1b0a3aL, 0x3a6cba56L, 0xc60ff194L, 0x31947094L, 
/* 170*/ 0x1d9ca9c8L, 0xfba81dc1L, 0x6c4a7b2fL, 0x01013684L, 0x5a8fef50L, 
/* 175*/ 0xda563535L, 0x40e59bb3L, 0x0effa16cL, 0xc5f3e9d1L, 0xf5740382L, 
/* 180*/ 0x41127021L, 0x485ec23eL, 0x6cc9a94bL, 0x5e0486d8L, 0x8fa00b97L, 
/* 185*/ 0xaf2ea709L, 0x41100eaeL, 0xd415be28L, 0x0aaf4af7L, 0x546032bdL, 
/* 190*/ 0x53d8280bL, 0x9797ac51L, 0xa3203f41L, 0x2623726bL, 0x9211f751L, 
/* 195*/ 0x888b4e83L, 0x8912e993L, 0x25577812L, 0x0fcb7c90L, 0xa6f096afL, 
/* 200*/ 0x9c8548cfL, 0x62fd22a2L, 0xb8e7b6c8L, 0xf1d694b3L, 0xdc595df4L, 
/* 205*/ 0xdb03823bL, 0x9f74a5faL, 0x892d56b1L, 0x5aaf1722L, 0x829b97beL, 
/* 210*/ 0xa4724a15L, 0x4fe6ceb9L, 0x0566963aL, 0x5794523aL, 0xe5f29329L, 
/* 215*/ 0x322feba9L, 0xedaeca4bL, 0x680fd19fL, 0x64e2a226L, 0x62cabd83L, 
/* 220*/ 0xf247a445L, 0xa7fa06fdL, 0x1044562dL, 0xbfe74566L, 0x35624238L, 
/* 225*/ 0x2347e045L, 0xf928d01dL, 0x4a848122L, 0xb5fe8624L, 0xcc158085L, 
/* 230*/ 0x006cfef6L, 0x128373e7L, 0x620b800aL, 0xa255c4cfL, 0x5422c2c8L, 
/* 235*/ 0x07031b96L, 0x4c793ed9L, 0xb616cef3L, 0xd5695c94L, 0x39f4774eL, 
/* 240*/ 0x6469a291L, 0xf7378d1fL, 0x83019a59L, 0x995789dfL, 0xb9cabb43L, 
/* 245*/ 0x75dbe225L, 0x6e2b9e07L, 0x253b406aL, 0x3b9c89feL, 0x21ef0b34L, 
/* 250*/ 0x87b537aeL, 0xef80bcfdL, 0xebef1d92L, 0x0a75da2dL, 0xddb1954fL, 
/* 255*/ 0xe746ee6aL
    /* End   of S Box 10  */  },


 {  /* Start of S Box 11  */

/*   0*/ 0x0536d6d0L, 0xdfd01a62L, 0xbbeb44c0L, 0x6e0d26b0L, 0xbe3b9805L, 
/*   5*/ 0x8f296e85L, 0x96ad6d06L, 0xb99b695cL, 0xbdba294cL, 0x75ec80bbL, 
/*  10*/ 0xa8f9545eL, 0x3ba46a0aL, 0xf2c37795L, 0x923a60d2L, 0x01cf0a98L, 
/*  15*/ 0x133729abL, 0x7d5684d0L, 0x15020e0cL, 0xbf107de4L, 0x2144a75eL, 
/*  20*/ 0x3f746f2dL, 0xce657b28L, 0x94ebb033L, 0x85dbf203L, 0x470cf87dL, 
/*  25*/ 0xce31a566L, 0xcf40b084L, 0x10fd0cbaL, 0x952e5fdfL, 0x04989f97L, 
/*  30*/ 0x312f7fd7L, 0xf199d474L, 0x2acb7523L, 0x807946daL, 0xe889fb3cL, 
/*  35*/ 0x28bf6b30L, 0x04e1698aL, 0x52e4bb1fL, 0xe66d4694L, 0x8560cffeL, 
/*  40*/ 0x15921be3L, 0x5acaff56L, 0x2adb40feL, 0x399ae2bfL, 0x7cce7c4eL, 
/*  45*/ 0xa939f190L, 0xa4c3276aL, 0x234fc471L, 0x1a73bbbbL, 0x3e23b1ecL, 
/*  50*/ 0x6536bdc8L, 0x637e6346L, 0x0ea3a82aL, 0x19a8403aL, 0x7c320139L, 
/*  55*/ 0xd928d11dL, 0x285d639cL, 0x3b969d8aL, 0xb9aa24bcL, 0x966b0de7L, 
/*  60*/ 0x9891ec00L, 0x931fa8dcL, 0x4cab0421L, 0x9929f7c3L, 0x4e5f2486L, 
/*  65*/ 0x31127131L, 0x2626b3a8L, 0xe261afa0L, 0x4ba82a0fL, 0x159f0998L, 
/*  70*/ 0x363c1022L, 0x62342681L, 0x8e6bfe8aL, 0x40a76ef2L, 0x9ccc4caeL, 
/*  75*/ 0x37806b63L, 0xf7b88107L, 0xb039835dL, 0x38c7352cL, 0x43476e58L, 
/*  80*/ 0xc680d196L, 0x674565cbL, 0x1b6bedbcL, 0x95a92f3fL, 0xccd1f027L, 
/*  85*/ 0x65db153bL, 0x437a634fL, 0x3e74bf28L, 0x18bdcebbL, 0x98fb84adL, 
/*  90*/ 0xb213a8d4L, 0x1cda0d23L, 0xaa146941L, 0x1296b112L, 0x6837aa7bL, 
/*  95*/ 0x31ba1911L, 0x73f4c3e9L, 0xe2bbad99L, 0x53d46b04L, 0x9c14e411L, 
/* 100*/ 0x815ffb74L, 0xe85b5612L, 0x85fcfaa0L, 0x4e088c13L, 0xe644e111L, 
/* 105*/ 0x3584de9dL, 0x0dae485eL, 0x3567e318L, 0x82a396c0L, 0xc738141bL, 
/* 110*/ 0xccda53feL, 0x6350082eL, 0x639c0861L, 0x906618aaL, 0xd0812da0L, 
/* 115*/ 0xd7d3ec27L, 0x8b103914L, 0xb01eeb3dL, 0x1bb2c555L, 0x92c09d32L, 
/* 120*/ 0xf90e38caL, 0x05517cc1L, 0xac7d1b0cL, 0x92480d50L, 0xad86f682L, 
/* 125*/ 0xa11ecb57L, 0x73b230b5L, 0xd94a3b60L, 0x9789723cL, 0x8355d8f0L, 
/* 130*/ 0x81722370L, 0x56c62881L, 0xc806bcf9L, 0xbb16a39bL, 0xe5ccc43eL, 
/* 135*/ 0x2adce3a6L, 0x4f1cc4b8L, 0x2a614d39L, 0x8f8033feL, 0x335d6bccL, 
/* 140*/ 0x0cae9a79L, 0xdf37a5e8L, 0x6fde61c0L, 0x8368a3f5L, 0x00b92f4cL, 
/* 145*/ 0xca87dc8aL, 0x86a75d84L, 0x190da820L, 0x594f8211L, 0xfb51b03eL, 
/* 150*/ 0xe30a175bL, 0xf61c7c5dL, 0xd96f93e9L, 0x72b663e4L, 0x96e79f34L, 
/* 155*/ 0x18b60e8cL, 0xa00973b3L, 0x3095d4adL, 0x8f4ed60fL, 0x71da5ebeL, 
/* 160*/ 0xbc2e219fL, 0x34fe0358L, 0xbf20dbecL, 0x10786cf2L, 0x1fcc8d7eL, 
/* 165*/ 0x8ed10115L, 0x348baeccL, 0x06a14938L, 0xa8e5b75eL, 0x0f4fbdd4L, 
/* 170*/ 0xf0723faeL, 0x2143e471L, 0x8798af31L, 0xd63637a6L, 0xf3e28f82L, 
/* 175*/ 0xa3704dcbL, 0xacc65627L, 0xf3a88f69L, 0x3bdc9d78L, 0x5b276418L, 
/* 180*/ 0x188ecb1eL, 0x4695853fL, 0xca417961L, 0x4a695a67L, 0xcab00e08L, 
/* 185*/ 0xef1b5a08L, 0x8f40035cL, 0x8f240eb9L, 0xa27c00f4L, 0xcf1cede2L, 
/* 190*/ 0x9bca6c59L, 0x096a701cL, 0xe1b2cff2L, 0xe5973fbfL, 0xfccd9348L, 
/* 195*/ 0xdb2aa162L, 0x55735de3L, 0x519c5e9eL, 0x845b784aL, 0xd265afcbL, 
/* 200*/ 0x10ce9ae5L, 0xf42c2c70L, 0x62532b5eL, 0x20396c35L, 0x1193a4faL, 
/* 205*/ 0xed36c863L, 0x86e69d54L, 0xb388e792L, 0x59e37df2L, 0x1cca3259L, 
/* 210*/ 0xe1f2dd6cL, 0x9e512101L, 0xd7bc140bL, 0x91d85b31L, 0x9299cb77L, 
/* 215*/ 0xaeb53872L, 0xab107917L, 0x5d70423bL, 0x89aa8784L, 0x05930ee5L, 
/* 220*/ 0xb5ef8d35L, 0x5e93f728L, 0xb6450293L, 0xa2fa926bL, 0x05477e45L, 
/* 225*/ 0x96306a27L, 0x2a7b4ab4L, 0x95dde5e3L, 0x9c3a1e68L, 0x1557ab28L, 
/* 230*/ 0xe41b52d8L, 0xbe39066dL, 0x79978c8cL, 0xe9099b2bL, 0xd44527feL, 
/* 235*/ 0x2e20e4e9L, 0x9c8eb9a3L, 0xf4355921L, 0x1af9bb26L, 0xd4918268L, 
/* 240*/ 0xf6ffa4ddL, 0x45ebe638L, 0xa7280c40L, 0xc08cedf9L, 0x95eb5d08L, 
/* 245*/ 0xec1b2042L, 0x69d12d7dL, 0x0201178cL, 0x8b61d436L, 0xbad6395fL, 
/* 250*/ 0x7214fbbcL, 0x8b010f12L, 0xb7611966L, 0xdd1a006dL, 0xc2d1a7edL, 
/* 255*/ 0x4a8bb5b9L
    /* End   of S Box 11  */  },


 {  /* Start of S Box 12  */

/*   0*/ 0xc49792faL, 0x73664683L, 0x2efe82c8L, 0x0e4780e3L, 0x1c7a38edL, 
/*   5*/ 0x7181b4deL, 0x25931cc0L, 0x33ab69ccL, 0xc3d1a5ebL, 0xdd3e0945L, 
/*  10*/ 0x7ccc7dd4L, 0xb7a21ac0L, 0xb9ebfa04L, 0x797f25c7L, 0x1197b5f2L, 
/*  15*/ 0x9b3da2c0L, 0x0e781538L, 0x84531954L, 0x06f6b43cL, 0xcd5b01eaL, 
/*  20*/ 0xa2990877L, 0xdecbe3fcL, 0x5ae99b81L, 0x4f1c3710L, 0x965dd3d2L, 
/*  25*/ 0x78c585b0L, 0xfe6e48e2L, 0x10503552L, 0xe9a47438L, 0x7153fe8eL, 
/*  30*/ 0xe087cd5dL, 0x31371abeL, 0x8b8eddb9L, 0xc9843f68L, 0x32332ae4L, 
/*  35*/ 0xb1b2c626L, 0x7d0c2d46L, 0x7049476eL, 0xc3725d76L, 0x8fb049a9L, 
/*  40*/ 0xbe1d34feL, 0x6790367eL, 0xb4445824L, 0xae519437L, 0x5eb122a1L, 
/*  45*/ 0xbc7bfc9aL, 0xf3ba2afcL, 0x2b86c6e0L, 0x3de8e87fL, 0x52f989c1L, 
/*  50*/ 0x92b3d3c0L, 0xe84ecfa5L, 0x7ba37558L, 0x56fbfe03L, 0x704f54bfL, 
/*  55*/ 0x04999f75L, 0x1900e95dL, 0x999f3a61L, 0xbe6facbaL, 0x8f874750L, 
/*  60*/ 0xf6f2146dL, 0x3cd74ddaL, 0x5a21cbcfL, 0x4909b656L, 0x32762778L, 
/*  65*/ 0x2e92285eL, 0x3677c1f0L, 0x631d0c68L, 0xce9d01bfL, 0x70f1e9fdL, 
/*  70*/ 0x71508e3cL, 0xdcc52985L, 0xb948c2f0L, 0x00e36298L, 0x0ccd3384L, 
/*  75*/ 0x94f12ebdL, 0xe3865a5dL, 0xf077c35dL, 0xe5ddafe6L, 0xbccfe901L, 
/*  80*/ 0x7c58bac6L, 0x3f800a3eL, 0x1e70e364L, 0x12218c6fL, 0x54bce149L, 
/*  85*/ 0xdd3b091bL, 0xa6a60dedL, 0xd826f7d9L, 0x8cb4efd8L, 0xbb7aef12L, 
/*  90*/ 0x8e7fff81L, 0xfdbe485eL, 0x134fc482L, 0xf84b9c25L, 0xb4ccc841L, 
/*  95*/ 0x52da51ffL, 0xf96e7147L, 0x84b11043L, 0x3abc580cL, 0x168841aaL, 
/* 100*/ 0x2f2ff518L, 0x7fb97c7cL, 0x1f3fc0e2L, 0x28ca0961L, 0xa47450f3L, 
/* 105*/ 0xaa459fc1L, 0x44560ed3L, 0x8ba0a734L, 0x885c73faL, 0x3364a921L, 
/* 110*/ 0xc7ff25d0L, 0x4c180d21L, 0xabc77c0dL, 0x1d267b9cL, 0xaa3c02f8L, 
/* 115*/ 0x4d144a1aL, 0x2dc64d2aL, 0x557b1422L, 0xcc0cc62bL, 0xada36f3eL, 
/* 120*/ 0x0f68f563L, 0xdc5493c4L, 0x4e705269L, 0x6cd54a5dL, 0x209d75a7L, 
/* 125*/ 0xb3c0eb71L, 0x1e67b5b3L, 0x6a9b0d97L, 0xa065cb06L, 0xe9df0939L, 
/* 130*/ 0x4ef1ff28L, 0xc8e487ddL, 0x70b1e970L, 0x7f610f0cL, 0xcd1e0198L, 
/* 135*/ 0x75d0f83eL, 0x9fa0de06L, 0x4397dcfaL, 0x9cdeea23L, 0x714f21baL, 
/* 140*/ 0x1d22ab97L, 0x776070f4L, 0xb9129adaL, 0xdd513131L, 0xea374f43L, 
/* 145*/ 0xfabcec09L, 0x26f9218cL, 0x770718d4L, 0x06e0b90bL, 0xdcab3e3aL, 
/* 150*/ 0xf2638059L, 0x7130c682L, 0x721b0ceeL, 0xfe2e4865L, 0x1e71b531L, 
/* 155*/ 0xda0c4c5bL, 0x4dea15dcL, 0x7f4439bcL, 0x8801b225L, 0x736ca920L, 
/* 160*/ 0x575d06c5L, 0x4fed022eL, 0x42359734L, 0x7b5fdd1fL, 0xd142cee9L, 
/* 165*/ 0x7e29929bL, 0x6bfc425eL, 0xc1d5d81aL, 0x9adb6d09L, 0xedf90924L, 
/* 170*/ 0xd457c583L, 0x68feab30L, 0xa2f7d344L, 0xba5c47c8L, 0x9b351fc4L, 
/* 175*/ 0x6daa5552L, 0x19a7119aL, 0xd8525c77L, 0xb2b54020L, 0xa2ead69eL, 
/* 180*/ 0xdff926fcL, 0x54eb4941L, 0x18ca3987L, 0x46cd2ee6L, 0xf5cf0269L, 
/* 185*/ 0x1f08fd16L, 0xde710909L, 0x39244e59L, 0x5a38c5f1L, 0x3ab89807L, 
/* 190*/ 0xe2acb0a7L, 0x8b2d45c8L, 0x1e445094L, 0xa40bfb03L, 0x567a2e40L, 
/* 195*/ 0x2dba1352L, 0x22d4b242L, 0x7ed1242bL, 0x09db7304L, 0x1eeab8f6L, 
/* 200*/ 0x8507fb0cL, 0x865b355dL, 0x1cdf90d3L, 0x5ead25a7L, 0x47cdfbe1L, 
/* 205*/ 0xfe581e9bL, 0x8d5794beL, 0xeef47872L, 0x5816d3d1L, 0xb5e8cde4L, 
/* 210*/ 0x3e7250b4L, 0xdcdd9459L, 0xb80392ddL, 0xdb1b5448L, 0x4e20f2c5L, 
/* 215*/ 0x1a4a864bL, 0x687318f3L, 0x31d2b2c8L, 0xae726ce1L, 0xa75b5f48L, 
/* 220*/ 0x77867515L, 0xf63ce753L, 0x5c46bd19L, 0x94fee060L, 0xc53caa53L, 
/* 225*/ 0x0a19e3f9L, 0x5abec56bL, 0xd0255894L, 0x7366a6abL, 0x7d9ab7baL, 
/* 230*/ 0xb7bab5baL, 0x6aef98d3L, 0x8032791fL, 0x20ad6277L, 0x64587c23L, 
/* 235*/ 0x454cbe2dL, 0xdc93248eL, 0x3144e45eL, 0x6f7a0ab8L, 0x7e3d9c92L, 
/* 240*/ 0x8786a518L, 0x938e4e51L, 0xba3f7f47L, 0x07b15113L, 0x811cfebeL, 
/* 245*/ 0x435c6f50L, 0x6487bbf3L, 0xefd8eeafL, 0xdb362e7eL, 0x52bc6779L, 
/* 250*/ 0x6e72cfb9L, 0x16725146L, 0x84e3163aL, 0xb1a036aeL, 0xb6f1aa8bL, 
/* 255*/ 0xacbf8c09L
    /* End   of S Box 12  */  },


 {  /* Start of S Box 13  */

/*   0*/ 0x94075e15L, 0x08fd6294L, 0x9201d1c0L, 0xae81da17L, 0x7abad8c5L, 
/*   5*/ 0x62e80a27L, 0xb48acb8bL, 0xbdcb6a3dL, 0xc808328aL, 0x358082dfL, 
/*  10*/ 0x3fae956aL, 0x33b1da77L, 0x8ff37d73L, 0x50c4eabbL, 0x126f506dL, 
/*  15*/ 0x12332be5L, 0x9e8ba790L, 0xe3a423abL, 0x6dddfb84L, 0x5a716b77L, 
/*  20*/ 0x16ceb2c1L, 0xee215cc0L, 0x10e676d0L, 0x094c7c2eL, 0xf5aead27L, 
/*  25*/ 0x325a5519L, 0x2c9cd140L, 0x01c37e09L, 0x3d2a88a1L, 0xfe1f4e76L, 
/*  30*/ 0x90ee2cd4L, 0x71e65ff8L, 0xdd52444fL, 0x12802807L, 0x7ced588cL, 
/*  35*/ 0x49a5211bL, 0xe516e012L, 0x9eadd2bdL, 0xb1876469L, 0x8901c353L, 
/*  40*/ 0x56876cf9L, 0x83577c86L, 0x5dce5069L, 0x121955cfL, 0x2fa4c804L, 
/*  45*/ 0xc0bdf684L, 0x52a13d8fL, 0x13cdc85fL, 0x605d1543L, 0x75bf51a7L, 
/*  50*/ 0xcf30f9c8L, 0x7c1d2a03L, 0xf9b34296L, 0x925eacedL, 0x855c9636L, 
/*  55*/ 0x4e0a6edcL, 0xfbb45f1eL, 0x08a9d748L, 0xc23413c7L, 0x68a371c9L, 
/*  60*/ 0x54525cbaL, 0xe690e3d7L, 0x58a8817dL, 0xfae884eaL, 0x269c2a7aL, 
/*  65*/ 0x2c23de8aL, 0x47b8df48L, 0xe4c96820L, 0x5183e86fL, 0xca52ba52L, 
/*  70*/ 0xad750d46L, 0x46473c89L, 0xe3169667L, 0xd12e664eL, 0x6cde1b69L, 
/*  75*/ 0xf171e007L, 0xde451494L, 0x40a6035eL, 0x93e319a0L, 0x144775b9L, 
/*  80*/ 0x212083f6L, 0x17ca9f92L, 0x1284f80cL, 0x9fb9ea80L, 0xec97d16bL, 
/*  85*/ 0x469bfcfbL, 0x09d1b79bL, 0x83d84f7aL, 0x00bb0005L, 0xdef84987L, 
/*  90*/ 0x59cb564fL, 0xcf838499L, 0x8c8b20c3L, 0xde017728L, 0x0161e617L, 
/*  95*/ 0x73eaa9ccL, 0x60e71fa5L, 0x36b684feL, 0x21944504L, 0x8fedaf24L, 
/* 100*/ 0xbcffffbbL, 0xf60782e7L, 0xa972a524L, 0x039d95a0L, 0x61a4bfd6L, 
/* 105*/ 0x2f0560f5L, 0x8afdd569L, 0xd0d96c5fL, 0x7ef56025L, 0xb09f2f37L, 
/* 110*/ 0xc314f6c2L, 0x15c11224L, 0xf3f2f0a8L, 0xa9d5cd9dL, 0x74e7e740L, 
/* 115*/ 0xb255b91cL, 0xc08c6130L, 0xfac85c18L, 0x8e57d8f1L, 0xc8962029L, 
/* 120*/ 0x05c1b2fcL, 0xa447bbb7L, 0xff6399c7L, 0x2563875aL, 0xb3a3e3dbL, 
/* 125*/ 0xc5720b8aL, 0xc91b3ab1L, 0xfbeccfbfL, 0xb93205d0L, 0x40494a61L, 
/* 130*/ 0x0b7fcccfL, 0x3a01f638L, 0x286c0708L, 0x22bc5a8cL, 0x96703e02L, 
/* 135*/ 0xc0d3fed6L, 0xfe33e945L, 0x7ddc5bbcL, 0xa81d9069L, 0xcf31e798L, 
/* 140*/ 0x2da6bbb6L, 0x2f983b00L, 0x0356c3e4L, 0x164bcf8eL, 0xb4b56e5bL, 
/* 145*/ 0x3bf0fc89L, 0xc74be583L, 0xe5017898L, 0xb370f105L, 0xaef5ac25L, 
/* 150*/ 0xf2dde857L, 0x0d5411c7L, 0x1bd864e2L, 0x7aa63ef6L, 0x860adb4fL, 
/* 155*/ 0x9c539a2aL, 0xdbdcb7e4L, 0xbde3afdbL, 0x82d49f5bL, 0x74fef491L, 
/* 160*/ 0x038cfb0aL, 0x59dcf1e4L, 0xd65b438bL, 0xd5353e3cL, 0x83c81f55L, 
/* 165*/ 0x6e723312L, 0x927dd7e0L, 0x8d1968fcL, 0x7cb113b4L, 0xcaa34564L, 
/* 170*/ 0xb73c5b69L, 0xaea972e0L, 0xdc460747L, 0x9f8157eaL, 0x3497af06L, 
/* 175*/ 0x27d56cf8L, 0x8587cc0eL, 0xcc0c3a84L, 0x29afe4c7L, 0x08ad3715L, 
/* 180*/ 0xa76570d9L, 0x5222fd42L, 0x764209bdL, 0x4212f275L, 0x20ee15d9L, 
/* 185*/ 0x5ff5a025L, 0x2c921ec7L, 0xf3339deaL, 0x02048bfdL, 0xa564333cL, 
/* 190*/ 0x3a9ef4f5L, 0x0df01983L, 0x4cc7e035L, 0x637fa758L, 0xb026c947L, 
/* 195*/ 0x70597541L, 0xfe3526a2L, 0x9a270bb7L, 0x9f6b7fceL, 0x4a5fc122L, 
/* 200*/ 0x09404c22L, 0x187a4f2bL, 0xd54c1558L, 0x8d01fd28L, 0x7cf753d7L, 
/* 205*/ 0x0f7a63b3L, 0x74d98c28L, 0x285f0a52L, 0x575a39b1L, 0x5e17687fL, 
/* 210*/ 0x8bf2e30bL, 0x2b4906a1L, 0x8a4900aeL, 0x065f5d50L, 0xebc82a12L, 
/* 215*/ 0x87d0d314L, 0x26e5b7c0L, 0x25442264L, 0xc339413eL, 0x5a1391baL, 
/* 220*/ 0x293d5e06L, 0x9dd5d78eL, 0xf258589eL, 0x86f23e66L, 0x9611d660L, 
/* 225*/ 0x7d026ddbL, 0x8b024003L, 0x1a7dcc45L, 0x6aa23effL, 0xc6dcd34cL, 
/* 230*/ 0x8b6818abL, 0x07a53a49L, 0x96de7691L, 0x665139d2L, 0xe46bc058L, 
/* 235*/ 0x6c697871L, 0x2ba79e68L, 0x7f637f9cL, 0xb50a6949L, 0x29d9b7bdL, 
/* 240*/ 0x181ca763L, 0xe022a67aL, 0xde56e14fL, 0x4ee5c52dL, 0x7e3e9073L, 
/* 245*/ 0xba9cad7dL, 0x6f4d4a78L, 0xcbaec4c2L, 0x3bfc69b7L, 0xfb939494L, 
/* 250*/ 0x59d183b6L, 0xb1f3a47bL, 0x5155221fL, 0x95466befL, 0xab01bd38L, 
/* 255*/ 0x0ff46358L
    /* End   of S Box 13  */  },


 {  /* Start of S Box 14  */

/*   0*/ 0x53781a4fL, 0x9d839ea5L, 0x051420c8L, 0x4ebb334bL, 0xd8f9689dL, 
/*   5*/ 0x54505060L, 0x43707b35L, 0x46da6aadL, 0xde20bf29L, 0x9dd20b69L, 
/*  10*/ 0x0281cee0L, 0xbfbf9a3dL, 0x460c0ff2L, 0x3709af90L, 0x22480bc7L, 
/*  15*/ 0x9a49a30aL, 0x2fad39e8L, 0x52f53d03L, 0xc4b331dcL, 0xf688b604L, 
/*  20*/ 0x79f36c1bL, 0xee87b494L, 0xd6d4512eL, 0xc37cb13bL, 0x44ff887cL, 
/*  25*/ 0xfcde3562L, 0x5aba799dL, 0x0125b6a0L, 0x81af9d1aL, 0x6beaae6dL, 
/*  30*/ 0x40468b4aL, 0xb184a542L, 0x3f16acd5L, 0x5b9b11a6L, 0xb6978634L, 
/*  35*/ 0xd1988c11L, 0x5e3193deL, 0xbc026d0bL, 0x9e8c7b4bL, 0x74515d1dL, 
/*  40*/ 0xfe018404L, 0x9f2eb2afL, 0xe738689fL, 0x87d01747L, 0x00977f66L, 
/*  45*/ 0xd3fff17fL, 0xb1984f11L, 0x1b03dabeL, 0x83c24207L, 0x9875298cL, 
/*  50*/ 0xedae1fc0L, 0x01ec8652L, 0x77b31fd4L, 0xdeb15ab7L, 0x9979d9acL, 
/*  55*/ 0x787b2c33L, 0xec58d5dfL, 0x76a2742fL, 0xc7f99bc5L, 0x50cebb32L, 
/*  60*/ 0xb3b38407L, 0x9f4888d4L, 0x562e471cL, 0xaac7437eL, 0x1bb33d7cL, 
/*  65*/ 0x19a385a7L, 0x6709ec90L, 0x7575c5e7L, 0xd478ce1eL, 0x25b48bb7L, 
/*  70*/ 0xe9a97b51L, 0xa1d83f8eL, 0x1ef359eeL, 0x917a7ae4L, 0xdcee023fL, 
/*  75*/ 0x5ef1a361L, 0xba13eeebL, 0x8fe5536eL, 0x40e9835bL, 0x8dcef062L, 
/*  80*/ 0xd6f85b25L, 0xee052406L, 0x15a8fdb3L, 0x1c4147a0L, 0x7582c28dL, 
/*  85*/ 0xbfebf0eaL, 0x6c0d513aL, 0x2d7a972cL, 0x74c22222L, 0xf076a4fcL, 
/*  90*/ 0x2427bdfdL, 0xa067cfc4L, 0xf5b67b04L, 0xb3b6513cL, 0x6df703edL, 
/*  95*/ 0x930af2aaL, 0xe660ce03L, 0xe8bb08a8L, 0x187b420bL, 0x08521dbdL, 
/* 100*/ 0x59c0f94fL, 0x8d669852L, 0x34b57b56L, 0xee5f22feL, 0x2ed42eb9L, 
/* 105*/ 0x94b62239L, 0xc0a5acefL, 0x3512207bL, 0x739e5d60L, 0x2cdba44dL, 
/* 110*/ 0xcf49c7a4L, 0xfe892726L, 0x3a1d6434L, 0x2595108fL, 0x4e93db97L, 
/* 115*/ 0x38a6170eL, 0x72417546L, 0x9f15850dL, 0x3fa2d9c7L, 0xd379f114L, 
/* 120*/ 0x1c2b7f84L, 0x7b4ae3baL, 0x9156df15L, 0xff00c456L, 0x36ca62f0L, 
/* 125*/ 0xd8243b93L, 0x74cfcfafL, 0x9d3d90d6L, 0xc20e5fa9L, 0xa6c37ca9L, 
/* 130*/ 0xb9fea877L, 0x9b3f5684L, 0xcf072480L, 0xe508b6fdL, 0x7ec27b6cL, 
/* 135*/ 0x1bd6046eL, 0x4eb6f394L, 0xa602e97eL, 0xb55b469eL, 0x0d33bc86L, 
/* 140*/ 0x3d2accd5L, 0xc8c1062cL, 0x5e990bfeL, 0x6f344edaL, 0x9e337d53L, 
/* 145*/ 0x6b251c08L, 0x778db98bL, 0x430bd85dL, 0x6001280eL, 0x7f4f2b21L, 
/* 150*/ 0x02365145L, 0x98786c0cL, 0xb494cce7L, 0x051e1377L, 0x0e94f14cL, 
/* 155*/ 0x5ea9d9e9L, 0x78cd59fdL, 0xfc9205faL, 0x7ba88b71L, 0x86704f03L, 
/* 160*/ 0xaebbe040L, 0x64dbffaaL, 0x69600fd3L, 0x2f0cae5aL, 0x455f50b1L, 
/* 165*/ 0x4ebac398L, 0xc9ee7b72L, 0x495df7eeL, 0x6da7c97eL, 0xa85e91b3L, 
/* 170*/ 0x9a11e13eL, 0xd4443990L, 0xf7a53b59L, 0x64a7570cL, 0xecfa4f38L, 
/* 175*/ 0xe1ff748fL, 0xf2688661L, 0xa1b50781L, 0xa088986fL, 0x5e50a9abL, 
/* 180*/ 0x6ed0dbb7L, 0x6079b044L, 0xc5cad9d3L, 0x4d77c6f4L, 0x5bfe193aL, 
/* 185*/ 0x8fe25334L, 0x7bc31474L, 0xae32dd8bL, 0xbac140faL, 0x2000ee51L, 
/* 190*/ 0x82704743L, 0x7fb3ed3fL, 0x8a5971d7L, 0x33d363acL, 0x1ae3654eL, 
/* 195*/ 0xc2e9e720L, 0xcb968bf1L, 0xb66ce133L, 0x14fb7b77L, 0x76d4da5eL, 
/* 200*/ 0x8d899e49L, 0xabaa58f8L, 0x8fc88beeL, 0xbb64c5aaL, 0xa130aadeL, 
/* 205*/ 0x119db9ebL, 0x7b4a8381L, 0x52ba9b33L, 0x568d9f80L, 0xf845031aL, 
/* 210*/ 0xc9727652L, 0x6ab569f9L, 0x6c908e70L, 0x40a35667L, 0x976f5160L, 
/* 215*/ 0xf37531ecL, 0xe357669cL, 0x0ab682f1L, 0xd701369cL, 0xfddbe21dL, 
/* 220*/ 0xecd437e6L, 0x457eb8b8L, 0x99590404L, 0x69f69c6bL, 0x56f6027eL, 
/* 225*/ 0xf1ebe7bdL, 0xcb55cbaaL, 0x55c63ff6L, 0x41deb632L, 0x1e1effdfL, 
/* 230*/ 0x6f077b8dL, 0xb35bcccfL, 0x9d6a6324L, 0xadf6003eL, 0x747e259eL, 
/* 235*/ 0x838542b4L, 0x6bbc1943L, 0xbd830acaL, 0xfa9bc8dbL, 0xc375c1e7L, 
/* 240*/ 0xaab3a8afL, 0x3ed5fe93L, 0xf17c5446L, 0x851a3a47L, 0x6a5f3138L, 
/* 245*/ 0x20cdeb8aL, 0x6af3d9eeL, 0xa8749bd5L, 0x8bc1b3ffL, 0x8479c2beL, 
/* 250*/ 0x443058c3L, 0x4c74e6afL, 0x2ed82ee3L, 0x69ec9110L, 0xaf21c0d6L, 
/* 255*/ 0x62393ba7L
    /* End   of S Box 14  */  },


 {  /* Start of S Box 15  */

/*   0*/ 0x1d5beef3L, 0xb9a5d8feL, 0xc86c5af3L, 0xa6dbd37fL, 0x805f9f90L, 
/*   5*/ 0xe537dbb1L, 0xefbef431L, 0x0d32464dL, 0x6c001050L, 0x7865bea9L, 
/*  10*/ 0x7fbd7d84L, 0xcd46aa4fL, 0xa05d8245L, 0x644f81b5L, 0x6758d60cL, 
/*  15*/ 0xe5e7dd75L, 0x4c47e34fL, 0xc8b535f6L, 0xb79020a7L, 0x7533f1bfL, 
/*  20*/ 0x40dc158cL, 0x85d8c94aL, 0x70834a67L, 0x6e2c052eL, 0xbd1e37deL, 
/*  25*/ 0xa9973dc3L, 0x8003544bL, 0xbfb1e9b1L, 0x72ec3a44L, 0x26f29260L, 
/*  30*/ 0x093f4f53L, 0x68e2be68L, 0xaf661ceeL, 0x1c09d632L, 0xeb082a8fL, 
/*  35*/ 0x89cf6344L, 0x449defadL, 0x59bdfb17L, 0x348cd5d0L, 0x0349f834L, 
/*  40*/ 0x325f9290L, 0x0f0cf121L, 0xd69d7055L, 0xe56f7d58L, 0x98ce2697L, 
/*  45*/ 0x2df8e65fL, 0xe05a0beeL, 0x3f31c3a0L, 0x56da99c2L, 0x9391bcb1L, 
/*  50*/ 0x52b467abL, 0xd1a0090cL, 0x7c81fd12L, 0x71d56228L, 0x3dc9b38dL, 
/*  55*/ 0xebba3f9dL, 0x0be52185L, 0xb8b6f8c3L, 0x6f6be093L, 0x6e613542L, 
/*  60*/ 0xe2e5462dL, 0x67337e82L, 0x0ab9fccdL, 0x39b42c1bL, 0x31815aeaL, 
/*  65*/ 0x6e6dc565L, 0x0eb4e90bL, 0x7db4f319L, 0xf8ca3fcaL, 0xdd321c7dL, 
/*  70*/ 0x794ac68eL, 0x185faa2aL, 0x08ae04cfL, 0xa5a433a9L, 0x3d8d8315L, 
/*  75*/ 0x1c973160L, 0x803fbaf8L, 0xd5b24bf9L, 0x695c21d0L, 0x788cb9dbL, 
/*  80*/ 0x606d4f35L, 0x7d7c226dL, 0xfde8aeb0L, 0x4c0c1059L, 0xa846c5a7L, 
/*  85*/ 0x7ec30a06L, 0xf90f1cb3L, 0x7939580cL, 0x59bc2c4dL, 0xd6d6b3c3L, 
/*  90*/ 0x4ed36bdbL, 0x0e0281d3L, 0x62de62f7L, 0x97754ba4L, 0x0b439927L, 
/*  95*/ 0x0b8799ceL, 0xd39c89d5L, 0xc0b0c4a9L, 0x2050b898L, 0x50a882ddL, 
/* 100*/ 0xacf79fd7L, 0x52a82dd3L, 0xbe08a72cL, 0x1e665b11L, 0xde0d770eL, 
/* 105*/ 0x4b3b7621L, 0x946d86e5L, 0x43c00579L, 0x78a04e49L, 0x9d7c9f93L, 
/* 110*/ 0xe26e46b2L, 0xc1c6aef5L, 0x7af006b9L, 0x5848a929L, 0x980cf6b4L, 
/* 115*/ 0xb87928a6L, 0xd4fb9e4cL, 0x6ac093e4L, 0xb64576d9L, 0x06c7827bL, 
/* 120*/ 0xa78316f4L, 0xe5e57dc3L, 0x2d3be623L, 0xbdb2dc64L, 0xd2c77ed0L, 
/* 125*/ 0xd8b628c6L, 0x0ccd3682L, 0xcc59f771L, 0x65a7b7d0L, 0x1314c2edL, 
/* 130*/ 0x43fc7714L, 0x438d02a2L, 0x5024e0f5L, 0xc62d4d39L, 0xf3c798dbL, 
/* 135*/ 0x236d0d08L, 0xa45cf93eL, 0xd2d3b9a8L, 0xfb4d89a6L, 0x6bf9d882L, 
/* 140*/ 0x6021e2abL, 0x5625f43dL, 0x6b617ba5L, 0x1b119420L, 0x8493bc2cL, 
/* 145*/ 0x222320e5L, 0x43203dc8L, 0x13e530f3L, 0x00a076d1L, 0x66ce3cc1L, 
/* 150*/ 0x738cef00L, 0x8456bce9L, 0xf56a00bbL, 0x030538c2L, 0x1c93716cL, 
/* 155*/ 0x5c6328f4L, 0x41b08aa9L, 0x08e804e7L, 0x0d48e4fcL, 0x9e1c6524L, 
/* 160*/ 0xf7b2f5ccL, 0x7577c121L, 0x769836a0L, 0x37719277L, 0x04613002L, 
/* 165*/ 0x4ba36e9eL, 0x38957979L, 0x3873bfffL, 0x7aab6b6dL, 0x787beb20L, 
/* 170*/ 0x612d9d66L, 0x9211ac9bL, 0x579276fcL, 0x0eef59d6L, 0xe3639087L, 
/* 175*/ 0x546b8a5bL, 0x9e2662afL, 0x0c0fa6a1L, 0xee4474ccL, 0x8f42474fL, 
/* 180*/ 0x4c554e77L, 0x63ccd4afL, 0x30d24826L, 0x11d4e558L, 0x43310a62L, 
/* 185*/ 0x2124e3c2L, 0xfbfbfcb4L, 0x0c136485L, 0xb1b9a683L, 0x4829e109L, 
/* 190*/ 0x1ec28156L, 0x5fefd2d6L, 0x89dd23c7L, 0xd8dbc065L, 0x9934052dL, 
/* 195*/ 0x1a66214cL, 0xb89e902fL, 0xbf288ff4L, 0x7d535a27L, 0x3e8a50e6L, 
/* 200*/ 0x5ffaddacL, 0x0f122ea8L, 0xc80d9036L, 0xba4a70a4L, 0x4f030a5dL, 
/* 205*/ 0xc7a8bd70L, 0x7c65b579L, 0xaea67f86L, 0xa7b92812L, 0xd7ea2d6cL, 
/* 210*/ 0x8978cbd1L, 0xeabe5f9cL, 0x780a160cL, 0x5fb97d8dL, 0xfd18a15cL, 
/* 215*/ 0x9f631fc7L, 0x9008f42aL, 0x3034adc2L, 0xda6377fcL, 0xbbb4bf16L, 
/* 220*/ 0x21a2b35cL, 0x896bce2bL, 0x1f4c3ec0L, 0x20b14089L, 0x1ae851b2L, 
/* 225*/ 0x2a2ecea8L, 0xbce0c5b9L, 0x0e5ab111L, 0x6ccbe03dL, 0x339eaf5aL, 
/* 230*/ 0xb2114cc5L, 0x438002dcL, 0x255a5fdbL, 0xa5aa6120L, 0x2ffda3f6L, 
/* 235*/ 0xe17243bcL, 0x3775afaeL, 0x7f62121aL, 0xf577ea5cL, 0xe7f055b1L, 
/* 240*/ 0xb14cde96L, 0xb1b6a428L, 0x249c02d5L, 0x552b57e9L, 0xa4cffea1L, 
/* 245*/ 0x5cb7166bL, 0xba5e1a73L, 0x2cf14936L, 0xeedfeed1L, 0x5e5368c2L, 
/* 250*/ 0xb9cc0345L, 0x5b640ba7L, 0x919bcf35L, 0xb9acaa4dL, 0x10d6db2bL, 
/* 255*/ 0xf284be3cL
    /* End   of S Box 15  */  }
};

#ifdef EXTRA_FUNC
/*
 * The following routine is a simple error exit routine  -- it prints a
 * message and aborts
 */
void ErrAbort (char *s)
{
	fprintf (stderr, "%s\n", s);
	exit (1);
}


/*
 * The following routine converts a byte array to an array of word32
 * int.  It is primarily intended to eliminate the byte-ordering problem.
 * VAXes order the bytes in a character array differently than SUN's do. This
 * routine should be portable across different computer architectures.
 * However, it is not very efficient.
 */
void ConvertChunkOfBytes (char* charBuffer,word32* wordBuffer)
{
	int     i;
	word32 t0, t1, t2, t3;

	for (i = 0; i < CHUNK_SIZE; i++) {
		t0 = charBuffer[4*i];
		t1 = charBuffer[4*i + 1];
		t2 = charBuffer[4*i + 2];
		t3 = charBuffer[4*i + 3];
		t0 &= 0xffL;
		t1 &= 0xffL;
		t2 &= 0xffL;
		t3 &= 0xffL;
		wordBuffer[i] = (t0 << 24) | (t1 << 16) | (t2 << 8) | t3;
	};
}

/*
 * The following routine trys to read 4*"CHUNK_SIZE" bytes from the input
 * file. It will only return a non-full buffer if an EOF is encountered.
 * 
 * It returns the number of bytes actually read.  If there are any errors, it
 * aborts.  If this routine cannot read all the bytes it's supposed to, it
 * pads the output array, "buf", with trailing 0 bytes.
 */
int ReadChunk (word32* buf)
{
	char    charBuf[CHUNK_SIZE*4];
	int     byteCount;
	int     i;

	byteCount = fread (charBuf, 1, CHUNK_SIZE*4, stdin);
	if (byteCount < 0)
			ErrAbort ("error on read");
	/* Zero out rest of buffer  */
	for (i = byteCount; i < CHUNK_SIZE*4; i++)
		charBuf[i] = 0;
	/*
	 * The following conversion is required for machines with
	 * byte-ordering unlike the SUN's (68000's or SPARC)
	 */
	ConvertChunkOfBytes (charBuf, buf);
	return (byteCount);
}
#endif // EXTRA_FUNC

/*
 * HashN is a conceptually simpler and more general version of Hash512.
 * It accepts an input of
 * INPUT_BLOCK_SIZE 32-bit words and produces an output of
 * OUTPUT_BLOCK_SIZE 32-bit words.  The INPUT_BLOCK_SIZE must be at
 * least two words larger than the output, or a serious degradation
 * in security will occur.  In addition, the use of outputs less
 * than 128 bits will often significantly reduce security.  While
 * possible, it requires great caution.
 */
void HashN (word32* output, word32* input)
{
	static int shiftTable[4] = {16, 8, 16, 24};
	/* the array of data being hashed  */
	word32 block[INPUT_BLOCK_SIZE];
	word32 SBoxEntry;	/* just a temporary */
	int     shift;
	int     i;
	int     index;
	int     next, last;
	int     byteInWord;

	/* initialize the block to be encrypted from the input  */
	for (i = 0; i < INPUT_BLOCK_SIZE; i++)
		block[i] = input[i];

	for (index = 0; index < SECURITY_LEVEL; index++) {
		for (byteInWord = 0; byteInWord < 4; byteInWord++) {
			for (i = 0; i < INPUT_BLOCK_SIZE; i++) {
				/* compute i+1 and i-1 mod INPUT_BLOCK_SIZE */
				next = (i + 1) & MASK;
				last = (i + MASK) & MASK;
				/* Load an entry from the S-box  */
				SBoxEntry = standardSBoxes
					[2*index + ((i / 2) & 1)]
					[block[i] & 0xffL];
				/*
				 * and XOR that entry with the preceding and
				 * following words
				 */
				block[next] ^= SBoxEntry;
				block[last] ^= SBoxEntry;
			};
			/*
			 * Rotate right all 32-bit words in the entire block
			 * at once.
			 */
			shift = shiftTable[byteInWord];
			for (i = 0; i < INPUT_BLOCK_SIZE; i++)
				block[i] = (block[i] >> shift) |
					(block[i] << (32 - shift));

		};		/* end of byteInWord going from 0 to 3 */
	};			/* end of index going from 0 to
				 * SECURITY_LEVEL-1 */

	for (i = 0; i < OUTPUT_BLOCK_SIZE; i++)
		output[i] = input[i] ^ block[MASK - i];
};


/*
 * Hash512 is a more efficient and specialized version of HashN.
 * It accepts an input of INPUT_BLOCK_SIZE 32-bit words and
 * produces an output of
 * OUTPUT_BLOCK_SIZE 32-bit words.  The INPUT_BLOCK_SIZE must be at
 * least two words larger than the output, or a serious degradation
 * in security will occur.  In addition, the use of outputs less
 * than 128 bits will often significantly reduce security.  While
 * possible, it requires great caution.
 */
void Hash512 (word32* output,word32* input)
{
	static int shiftTable[4] = {16, 8, 16, 24};
	/* the array of data being hashed  */
	word32	block[INPUT_BLOCK_SIZE];
	word32	SBE;	/* just a temporary */
	int     shift, leftShift;
	int     i;
	int     index;
	int     next, last;
	int     byteInWord;
	word32	*SBox0;
	word32	*SBox1;
	word32	B00,B01,B02,B03,B04,B05,B06,B07,B08,B09,B10,B11,B12,B13,B14,B15;

	/* initialize the block to be encrypted from the input  */
	B00 = input[0];
	B01 = input[1];
	B02 = input[2];
	B03 = input[3];
	B04 = input[4];
	B05 = input[5];
	B06 = input[6];
	B07 = input[7];
	B08 = input[8];
	B09 = input[9];
	B10 = input[10];
	B11 = input[11];
	B12 = input[12];
	B13 = input[13];
	B14 = input[14];
	B15 = input[15];


	for (index = 0; index < SECURITY_LEVEL; index++) {
		SBox0 = standardSBoxes[2*index+0];
		SBox1 = standardSBoxes[2*index+1];
		for (byteInWord = 0; byteInWord < 4; byteInWord++) {
			round_snefru(B15,B00,B01,SBox0);
			round_snefru(B00,B01,B02,SBox0);
			round_snefru(B01,B02,B03,SBox1);
			round_snefru(B02,B03,B04,SBox1);
			round_snefru(B03,B04,B05,SBox0);
			round_snefru(B04,B05,B06,SBox0);
			round_snefru(B05,B06,B07,SBox1);
			round_snefru(B06,B07,B08,SBox1);
			round_snefru(B07,B08,B09,SBox0);
			round_snefru(B08,B09,B10,SBox0);
			round_snefru(B09,B10,B11,SBox1);
			round_snefru(B10,B11,B12,SBox1);
			round_snefru(B11,B12,B13,SBox0);
			round_snefru(B12,B13,B14,SBox0);
			round_snefru(B13,B14,B15,SBox1);
			round_snefru(B14,B15,B00,SBox1);
			/*
			 * Rotate right all 32-bit words in the entire block
			 * at once.
			 */
			shift = shiftTable[byteInWord];
			leftShift = 32-shift;
			rotate(B00);
			rotate(B01);
			rotate(B02);
			rotate(B03);
			rotate(B04);
			rotate(B05);
			rotate(B06);
			rotate(B07);
			rotate(B08);
			rotate(B09);
			rotate(B10);
			rotate(B11);
			rotate(B12);
			rotate(B13);
			rotate(B14);
			rotate(B15);
		};		/* end of byteInWord going from 0 to 3 */
	};			/* end of index going from 0 to
				 * SECURITY_LEVEL-1 */
	output[0] = input[0] ^ B15;
	output[1] = input[1] ^ B14;
	output[2] = input[2] ^ B13;
	output[3] = input[3] ^ B12;
#if OUTPUT_BLOCK_SIZE == 4
    return;
#else
	output[4] = input[4] ^ B11;
	output[5] = input[5] ^ B10;
	output[6] = input[6] ^ B09;
	output[7] = input[7] ^ B08;
#endif

	//ErrAbort("Bad value for OUTPUT_BLOCK_SIZE");
};

#ifdef EXTRA_FUNC
/*
 * This routine increments a 64-bit counter by the given increment.
 */
void Increment64BitCounter (word32* counter, long increment)
{
	word32 maxInt = 0xffffffffL;

	if ( (maxInt-counter[1]) < increment) {
		/*  Overflow from the lower 32 bits  */
		if (counter[0] == maxInt)
			ErrAbort("64-bit counter overflowed");
		/* bump the upper 32 bits  */
		counter[0]++;
		/* and then increment the lower 32 bits */
		/* without ever overflowing! */
		counter[1] = maxInt-counter[1];
		counter[1] = increment - counter[1];
	}
	else
	/* increment the total number of bits read */
	counter[1] += increment;
}


/*
 * The main program reads the input, hashes it, and prints the result.
 * 
 * The basic idea is simple.  As an example, if H is the hash function that
 * produces 128-bit outputs, and if we pick an input string that is 3
 * "chunks" long then we are computing:
 * 
 * output = H( H(  H(  H( 0 || chunk[0])  || chunk[1])
 *                          || chunk[2])  || bit-length)
 * 
 * "bit-length" is a "chunk" sized field into which has been put the length of
 * the input, in bits, right justified.  Note that the size of a "chunk" is
 * just the input size minus the output size (typically 48 bytes or 12
 * words).
 * 
 * "0" is a vector of 0 bits of the same size (in bits) as the output of H
 * (i.e., typically 128 bits).
 * 
 * "||" is the concatenation operator, and is used to concatenate the output
 * field of the preceding computation of H with the next "chunk" of bits from
 * the input.
 * 
 * "chunk" is an array which holds the input in words.  The final element of the
 * array is left justified and zero-filled on the right.
 * 
 */

void main ()
{
	int     i;
	word32 hash[INPUT_BLOCK_SIZE];
	word32 bitCount[2];	/* the 64-bit count of the number of
					 * bits in the input */
	long int byteCount;	/* the count of the number of bytes we just
				 * read */

	/* Test for various error conditions and logic problems  */
	if (SECURITY_LEVEL*2 > MAX_SBOX_COUNT)
		ErrAbort ("Too few S-boxes for specified SECURITY_LEVEL");
	if (OUTPUT_BLOCK_SIZE < 4)
		ErrAbort ("OUTPUT_BLOCK_SIZE too small");
	if ((INPUT_BLOCK_SIZE & MASK) != 0)
		ErrAbort ("logic error, INPUT_BLOCK_SIZE not a power of 2");
	if ((INPUT_BLOCK_SIZE % 4) != 0)
		ErrAbort ("logic error, INPUT_BLOCK_SIZE not a multiple of 4");
	if (OUTPUT_BLOCK_SIZE > INPUT_BLOCK_SIZE - 2)
		ErrAbort ("logic error, OUTPUT_BLOCK_SIZE is too big");
	if (CHUNK_SIZE < 2)
		ErrAbort ("logic error, CHUNK_SIZE is too small");

	/*
	 * The error condtions have now been checked -- everything should
	 * work smoothly
	 */
	bitCount[0] = 0;
	bitCount[1] = 0;
	for (i = 0; i < INPUT_BLOCK_SIZE; i++)
		hash[i] = 0;	/* initialize hash  */
	/*
	 * Hash each chunk in the input (either 48 byte chunks or 32 byte
	 * chunks)  -- and keep the result in hash.  Note that the first 16
	 * (32) bytes of hash holds the output of the previous hash
	 * computation done during the previous iteration of the loop
	 */
	do {
		/* Get the next chunk */
		byteCount = ReadChunk (&hash[OUTPUT_BLOCK_SIZE]);
		Increment64BitCounter (bitCount, 8*byteCount);
		/* hash in the block we just read  */
		if (byteCount > 0)
			Hash512 (hash, hash);
	} while (byteCount > 0);  /* end of while */

	/*
	 * Put the 64-bit bit-count into the final 64-bits of the block about
	 * to be hashed
	 */
	hash[INPUT_BLOCK_SIZE - 2] = bitCount[0];	/* upper 32 bits of
							 * count */
	hash[INPUT_BLOCK_SIZE - 1] = bitCount[1];	/* lower 32 bits of
							 * count */
	/* Final hash down.  */
	Hash512 (hash, hash);

	/*
	 * the first OUTPUT_BLOCK_SIZE words of "hash" now hold the hashed
	 * result, which is printed on standard output
	 */
	for (i = 0; i < OUTPUT_BLOCK_SIZE; i++)
		printf (" %08lx", hash[i]);
	/*
	 * Note that if the user wishes to view the output as a sequence
	 * of bytes, then the byte order is the same as the order
	 * in which the bytes are printed by "printf" above.  The
	 * first byte (designated byte 0) is the left-most byte
	 * printed by "printf" above.  The last byte (designated
	 * byte 15) is the right-most byte printed.
	 * This can also be viewed as:
	 *
	 * the first byte is the most significant byte of hash[0],
	 * the second byte is the second most significant byte of hash[0],
	 * the third byte is the third most significant byte of hash[0],
	 * the fourth byte is the least significant byte of hash[0],
	 * the fifth byte is the most significant byte of hash[1],
	 * etc.  This process continues until the last byte is reached.
	 * The last byte is the least significant byte of hash[3].
         *
	 * This is basically "big-endian" or network byte order.
         *
	 * Although the use of the full 128 bits of output is recommended,
	 * in some applications it will be both useful and safe to use
	 * a smaller output.  From a purely technical point of view, which
	 * bytes are retained and which are discarded is not an issue
	 * of any great significance.  If there is any issue of standardization
	 * in the particular application, then the bytes that should be
	 * retained are the left-most bytes printed out by "printf" above, and
	 * the bytes that are to be discarded are the right-most bytes
	 * printed out by "printf" above.  That is, the most significant
	 * (left most, lower numbered) bytes are retained, while the
	 * least significant (right most, higher numbered) bytes are discarded.
         *
	 * When the output size is other than 128 bits, the above comments
	 * should be extended in the obvious fashion.
	 */
	printf ("\n");
	exit (0);
}
 #endif // EXTRA_FUNC
#endif // USE_SNEFRU

//============================================================================
#ifdef USE_RMD128
/********************************************************************\
 *
 *      FILE:     rmd128.c
 *
 *      CONTENTS: A sample C-implementation of the RIPEMD-128
 *                hash-function. This function is a plug-in substitute 
 *                for RIPEMD. A 160-bit hash result is obtained using
 *                RIPEMD-160.
 *      TARGET:   any computer with an ANSI C compiler
 *
 *      AUTHOR:   Antoon Bosselaers, ESAT-COSIC
 *      DATE:     1 March 1996
 *      VERSION:  1.0
 *
 *      Copyright (c) Katholieke Universiteit Leuven
 *      1996, All Rights Reserved
 *
 *  Conditions for use of the RIPEMD-160 Software
 *
 *  The RIPEMD-160 software is freely available for use under the terms and
 *  conditions described hereunder, which shall be deemed to be accepted by
 *  any user of the software and applicable on any use of the software:
 * 
 *  1. K.U.Leuven Department of Electrical Engineering-ESAT/COSIC shall for
 *     all purposes be considered the owner of the RIPEMD-160 software and of
 *     all copyright, trade secret, patent or other intellectual property
 *     rights therein.
 *  2. The RIPEMD-160 software is provided on an "as is" basis without
 *     warranty of any sort, express or implied. K.U.Leuven makes no
 *     representation that the use of the software will not infringe any
 *     patent or proprietary right of third parties. User will indemnify
 *     K.U.Leuven and hold K.U.Leuven harmless from any claims or liabilities
 *     which may arise as a result of its use of the software. In no
 *     circumstances K.U.Leuven R&D will be held liable for any deficiency,
 *     fault or other mishappening with regard to the use or performance of
 *     the software.
 *  3. User agrees to give due credit to K.U.Leuven in scientific publications 
 *     or communications in relation with the use of the RIPEMD-160 software 
 *     as follows: RIPEMD-160 software written by Antoon Bosselaers, 
 *     available at http://www.esat.kuleuven.ac.be/~cosicart/ps/AB-9601/.
 *
\********************************************************************/

/*  header files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  

void MDinit(dword *MDbuf)
{
   MDbuf[0] = 0x66452a01UL;
   MDbuf[1] = 0xebcdab79UL;
   MDbuf[2] = 0x98badafeUL;
   MDbuf[3] = 0x10365476UL;

   return;
}

void compress(dword *MDbuf, dword *X)
{
   dword aa = MDbuf[0],  bb = MDbuf[1],  cc = MDbuf[2],  dd = MDbuf[3];
   dword aaa = MDbuf[0], bbb = MDbuf[1], ccc = MDbuf[2], ddd = MDbuf[3];

   /* round 1 */
   FF(aa, bb, cc, dd, X[ 0], 11);
   FF(dd, aa, bb, cc, X[ 1], 14);
   FF(cc, dd, aa, bb, X[ 2], 15);
   FF(bb, cc, dd, aa, X[ 3], 12);
   FF(aa, bb, cc, dd, X[ 4],  5);
   FF(dd, aa, bb, cc, X[ 5],  8);
   FF(cc, dd, aa, bb, X[ 6],  7);
   FF(bb, cc, dd, aa, X[ 7],  9);
   FF(aa, bb, cc, dd, X[ 8], 11);
   FF(dd, aa, bb, cc, X[ 9], 13);
   FF(cc, dd, aa, bb, X[10], 14);
   FF(bb, cc, dd, aa, X[11], 15);
   FF(aa, bb, cc, dd, X[12],  6);
   FF(dd, aa, bb, cc, X[13],  7);
   FF(cc, dd, aa, bb, X[14],  9);
   FF(bb, cc, dd, aa, X[15],  8);
                             
   /* round 2 */
   GG(aa, bb, cc, dd, X[ 7],  7);
   GG(dd, aa, bb, cc, X[ 4],  6);
   GG(cc, dd, aa, bb, X[13],  8);
   GG(bb, cc, dd, aa, X[ 1], 13);
   GG(aa, bb, cc, dd, X[10], 11);
   GG(dd, aa, bb, cc, X[ 6],  9);
   GG(cc, dd, aa, bb, X[15],  7);
   GG(bb, cc, dd, aa, X[ 3], 15);
   GG(aa, bb, cc, dd, X[12],  7);
   GG(dd, aa, bb, cc, X[ 0], 12);
   GG(cc, dd, aa, bb, X[ 9], 15);
   GG(bb, cc, dd, aa, X[ 5],  9);
   GG(aa, bb, cc, dd, X[ 2], 11);
   GG(dd, aa, bb, cc, X[14],  7);
   GG(cc, dd, aa, bb, X[11], 13);
   GG(bb, cc, dd, aa, X[ 8], 12);

   /* round 3 */
   HH(aa, bb, cc, dd, X[ 3], 11);
   HH(dd, aa, bb, cc, X[10], 13);
   HH(cc, dd, aa, bb, X[14],  6);
   HH(bb, cc, dd, aa, X[ 4],  7);
   HH(aa, bb, cc, dd, X[ 9], 14);
   HH(dd, aa, bb, cc, X[15],  9);
   HH(cc, dd, aa, bb, X[ 8], 13);
   HH(bb, cc, dd, aa, X[ 1], 15);
   HH(aa, bb, cc, dd, X[ 2], 14);
   HH(dd, aa, bb, cc, X[ 7],  8);
   HH(cc, dd, aa, bb, X[ 0], 13);
   HH(bb, cc, dd, aa, X[ 6],  6);
   HH(aa, bb, cc, dd, X[13],  5);
   HH(dd, aa, bb, cc, X[11], 12);
   HH(cc, dd, aa, bb, X[ 5],  7);
   HH(bb, cc, dd, aa, X[12],  5);

   /* round 4 */
   II(aa, bb, cc, dd, X[ 1], 11);
   II(dd, aa, bb, cc, X[ 9], 12);
   II(cc, dd, aa, bb, X[11], 14);
   II(bb, cc, dd, aa, X[10], 15);
   II(aa, bb, cc, dd, X[ 0], 14);
   II(dd, aa, bb, cc, X[ 8], 15);
   II(cc, dd, aa, bb, X[12],  9);
   II(bb, cc, dd, aa, X[ 4],  8);
   II(aa, bb, cc, dd, X[13],  9);
   II(dd, aa, bb, cc, X[ 3], 14);
   II(cc, dd, aa, bb, X[ 7],  5);
   II(bb, cc, dd, aa, X[15],  6);
   II(aa, bb, cc, dd, X[14],  8);
   II(dd, aa, bb, cc, X[ 5],  6);
   II(cc, dd, aa, bb, X[ 6],  5);
   II(bb, cc, dd, aa, X[ 2], 12);

   /* parallel round 1 */
   III(aaa, bbb, ccc, ddd, X[ 5],  8); 
   III(ddd, aaa, bbb, ccc, X[14],  9);
   III(ccc, ddd, aaa, bbb, X[ 7],  9);
   III(bbb, ccc, ddd, aaa, X[ 0], 11);
   III(aaa, bbb, ccc, ddd, X[ 9], 13);
   III(ddd, aaa, bbb, ccc, X[ 2], 15);
   III(ccc, ddd, aaa, bbb, X[11], 15);
   III(bbb, ccc, ddd, aaa, X[ 4],  5);
   III(aaa, bbb, ccc, ddd, X[13],  7);
   III(ddd, aaa, bbb, ccc, X[ 6],  7);
   III(ccc, ddd, aaa, bbb, X[15],  8);
   III(bbb, ccc, ddd, aaa, X[ 8], 11);
   III(aaa, bbb, ccc, ddd, X[ 1], 14);
   III(ddd, aaa, bbb, ccc, X[10], 14);
   III(ccc, ddd, aaa, bbb, X[ 3], 12);
   III(bbb, ccc, ddd, aaa, X[12],  6);

   /* parallel round 2 */
   HHH(aaa, bbb, ccc, ddd, X[ 6],  9);
   HHH(ddd, aaa, bbb, ccc, X[11], 13);
   HHH(ccc, ddd, aaa, bbb, X[ 3], 15);
   HHH(bbb, ccc, ddd, aaa, X[ 7],  7);
   HHH(aaa, bbb, ccc, ddd, X[ 0], 12);
   HHH(ddd, aaa, bbb, ccc, X[13],  8);
   HHH(ccc, ddd, aaa, bbb, X[ 5],  9);
   HHH(bbb, ccc, ddd, aaa, X[10], 11);
   HHH(aaa, bbb, ccc, ddd, X[14],  7);
   HHH(ddd, aaa, bbb, ccc, X[15],  7);
   HHH(ccc, ddd, aaa, bbb, X[ 8], 12);
   HHH(bbb, ccc, ddd, aaa, X[12],  7);
   HHH(aaa, bbb, ccc, ddd, X[ 4],  6);
   HHH(ddd, aaa, bbb, ccc, X[ 9], 15);
   HHH(ccc, ddd, aaa, bbb, X[ 1], 13);
   HHH(bbb, ccc, ddd, aaa, X[ 2], 11);

   /* parallel round 3 */   
   GGG(aaa, bbb, ccc, ddd, X[15],  9);
   GGG(ddd, aaa, bbb, ccc, X[ 5],  7);
   GGG(ccc, ddd, aaa, bbb, X[ 1], 15);
   GGG(bbb, ccc, ddd, aaa, X[ 3], 11);
   GGG(aaa, bbb, ccc, ddd, X[ 7],  8);
   GGG(ddd, aaa, bbb, ccc, X[14],  6);
   GGG(ccc, ddd, aaa, bbb, X[ 6],  6);
   GGG(bbb, ccc, ddd, aaa, X[ 9], 14);
   GGG(aaa, bbb, ccc, ddd, X[11], 12);
   GGG(ddd, aaa, bbb, ccc, X[ 8], 13);
   GGG(ccc, ddd, aaa, bbb, X[12],  5);
   GGG(bbb, ccc, ddd, aaa, X[ 2], 14);
   GGG(aaa, bbb, ccc, ddd, X[10], 13);
   GGG(ddd, aaa, bbb, ccc, X[ 0], 13);
   GGG(ccc, ddd, aaa, bbb, X[ 4],  7);
   GGG(bbb, ccc, ddd, aaa, X[13],  5);

   /* parallel round 4 */
   FFF(aaa, bbb, ccc, ddd, X[ 8], 15);
   FFF(ddd, aaa, bbb, ccc, X[ 6],  5);
   FFF(ccc, ddd, aaa, bbb, X[ 4],  8);
   FFF(bbb, ccc, ddd, aaa, X[ 1], 11);
   FFF(aaa, bbb, ccc, ddd, X[ 3], 14);
   FFF(ddd, aaa, bbb, ccc, X[11], 14);
   FFF(ccc, ddd, aaa, bbb, X[15],  6);
   FFF(bbb, ccc, ddd, aaa, X[ 0], 14);
   FFF(aaa, bbb, ccc, ddd, X[ 5],  6);
   FFF(ddd, aaa, bbb, ccc, X[12],  9);
   FFF(ccc, ddd, aaa, bbb, X[ 2], 12);
   FFF(bbb, ccc, ddd, aaa, X[13],  9);
   FFF(aaa, bbb, ccc, ddd, X[ 9], 12);
   FFF(ddd, aaa, bbb, ccc, X[ 7],  5);
   FFF(ccc, ddd, aaa, bbb, X[10], 15);
   FFF(bbb, ccc, ddd, aaa, X[14],  8);

   /* combine results */
   ddd += cc + MDbuf[1];               /* final result for MDbuf[0] */
   MDbuf[1] = MDbuf[2] + dd + aaa;
   MDbuf[2] = MDbuf[3] + aa + bbb;
   MDbuf[3] = MDbuf[0] + bb + ccc;
   MDbuf[0] = ddd;

   return;
}

void MDfinish(dword *MDbuf, byte *strptr, dword lswlen, dword mswlen)
{
   unsigned int i;                                 /* counter       */
   dword        X[16];                             /* message words */

   memset(X, 0, 16*sizeof(dword));

   /* put bytes from strptr into X */
   for (i=0; i<(lswlen&63); i++) {
      /* byte i goes into word X[i div 4] at pos.  8*(i mod 4)  */
      X[i>>2] ^= (dword) *strptr++ << (8 * (i&3));
   }

   /* append the bit m_n == 1 */
   X[(lswlen>>2)&15] ^= (dword)1 << (8*(lswlen&3) + 7);

   if ((lswlen & 63) > 55) {
      /* length goes to next block */
      compress(MDbuf, X);
      memset(X, 0, 16*sizeof(dword));
   }

   /* append length in bits*/
   X[14] = lswlen << 3;
   X[15] = (lswlen >> 29) | (mswlen << 3);
   compress(MDbuf, X);

   return;
}

#endif // USE_RMD128
//============================================================================
#ifdef USE_SAFER
/*******************************************************************************
*
* FILE:           safer.c
*
* DESCRIPTION:    block-cipher algorithm SAFER (Secure And Fast Encryption
*                 Routine) in its four versions: SAFER K-64, SAFER K-128,
*                 SAFER SK-64 and SAFER SK-128.
*
* AUTHOR:         Richard De Moliner (demoliner@isi.ee.ethz.ch)
*                 Signal and Information Processing Laboratory
*                 Swiss Federal Institute of Technology
*                 CH-8092 Zuerich, Switzerland
*
* DATE:           September 9, 1995
*
* CHANGE HISTORY:
*
*******************************************************************************/


/******************* Constants ************************************************/
#define TAB_LEN      256

/******************* Assertions ***********************************************/

/******************* Macros ***************************************************/
#define ROL2(x, n)    ((unsigned char)((unsigned int)(x) << (n)\
                                     |(unsigned int)((x) & 0xFF) >> (8 - (n))))
#define EXP(x)       exp_tab[(x) & 0xFF]
#define LOG(x)       log_tab[(x) & 0xFF]
#define PHT(x, y)    { y += x; x += y; }
#define IPHT(x, y)   { x -= y; y -= x; }

/******************* Types ****************************************************/
static unsigned char exp_tab[TAB_LEN];
static unsigned char log_tab[TAB_LEN];

/******************* Module Data **********************************************/

/******************* Functions ************************************************/
    /* 예제
    Safer_Init_Module();
    safer_key_t key;
    safer_block_t keybase = { 1,2,3,4,5,6,7,8 };
    safer_block_t orig = { 0, 9, 8, 7, 6, 5, 4, 3 };
    safer_block_t enc;
    safer_block_t dec;
    Safer_Expand_Userkey(keybase, keybase, SAFER_K64_DEFAULT_NOF_ROUNDS, 0, key);
    Safer_Encrypt_Block(orig, key, enc);
    Safer_Decrypt_Block(enc, key, dec);
    */
/******************************************************************************/
void Safer_Init_Module(void)
{   unsigned int i, exp;

    exp = 1;
    for (i = 0; i < TAB_LEN; i++)
    {
        exp_tab[i] = (unsigned char)(exp & 0xFF);
        log_tab[exp_tab[i]] = (unsigned char)i;
        exp = exp * 45 % 257;
    }
} /* Safer_Init_Module */

/******************************************************************************/
void Safer_Expand_Userkey(safer_block_t userkey_1,
                            safer_block_t userkey_2,
                            unsigned int nof_rounds,
                            int strengthened,
                            safer_key_t key)

{   unsigned int i, j;
    unsigned char ka[SAFER_BLOCK_LEN + 1];
    unsigned char kb[SAFER_BLOCK_LEN + 1];

    if (SAFER_MAX_NOF_ROUNDS < nof_rounds)
        nof_rounds = SAFER_MAX_NOF_ROUNDS;
    *key++ = (unsigned char)nof_rounds;
    ka[SAFER_BLOCK_LEN] = 0;
    kb[SAFER_BLOCK_LEN] = 0;
    for (j = 0; j < SAFER_BLOCK_LEN; j++)
    {
        ka[SAFER_BLOCK_LEN] ^= ka[j] = ROL2(userkey_1[j], 5);
        kb[SAFER_BLOCK_LEN] ^= kb[j] = *key++ = userkey_2[j];
    }
    for (i = 1; i <= nof_rounds; i++)
    {
        for (j = 0; j < SAFER_BLOCK_LEN + 1; j++)
        {
            ka[j] = ROL2(ka[j], 6);
            kb[j] = ROL2(kb[j], 6);
        }
        for (j = 0; j < SAFER_BLOCK_LEN; j++)
            if (strengthened)
                *key++ = (ka[(j + 2 * i - 1) % (SAFER_BLOCK_LEN + 1)]
                                + exp_tab[exp_tab[18 * i + j + 1]]) & 0xFF;
            else
                *key++ = (ka[j] + exp_tab[exp_tab[18 * i + j + 1]]) & 0xFF;
        for (j = 0; j < SAFER_BLOCK_LEN; j++)
            if (strengthened)
                *key++ = (kb[(j + 2 * i) % (SAFER_BLOCK_LEN + 1)]
                                + exp_tab[exp_tab[18 * i + j + 10]]) & 0xFF;
            else
                *key++ = (kb[j] + exp_tab[exp_tab[18 * i + j + 10]]) & 0xFF;
    }
    for (j = 0; j < SAFER_BLOCK_LEN + 1; j++)
        ka[j] = kb[j] = 0;
} /* Safer_Expand_Userkey */

/******************************************************************************/
void Safer_Encrypt_Block(safer_block_t block_in, safer_key_t key, 
                            safer_block_t block_out)
{   unsigned char a, b, c, d, e, f, g, h, t;
    unsigned int round;

    a = block_in[0]; b = block_in[1]; c = block_in[2]; d = block_in[3];
    e = block_in[4]; f = block_in[5]; g = block_in[6]; h = block_in[7];
    if (SAFER_MAX_NOF_ROUNDS < (round = *key)) round = SAFER_MAX_NOF_ROUNDS;
    while(round--)
    {
        a ^= *++key; b += *++key; c += *++key; d ^= *++key;
        e ^= *++key; f += *++key; g += *++key; h ^= *++key;
        a = EXP(a) + *++key; b = LOG(b) ^ *++key;
        c = LOG(c) ^ *++key; d = EXP(d) + *++key;
        e = EXP(e) + *++key; f = LOG(f) ^ *++key;
        g = LOG(g) ^ *++key; h = EXP(h) + *++key;
        PHT(a, b); PHT(c, d); PHT(e, f); PHT(g, h);
        PHT(a, c); PHT(e, g); PHT(b, d); PHT(f, h);
        PHT(a, e); PHT(b, f); PHT(c, g); PHT(d, h);
        t = b; b = e; e = c; c = t; t = d; d = f; f = g; g = t;
    }
    a ^= *++key; b += *++key; c += *++key; d ^= *++key;
    e ^= *++key; f += *++key; g += *++key; h ^= *++key;
    block_out[0] = a & 0xFF; block_out[1] = b & 0xFF;
    block_out[2] = c & 0xFF; block_out[3] = d & 0xFF;
    block_out[4] = e & 0xFF; block_out[5] = f & 0xFF;
    block_out[6] = g & 0xFF; block_out[7] = h & 0xFF;
} /* Safer_Encrypt_Block */

/******************************************************************************/
void Safer_Decrypt_Block(safer_block_t block_in, safer_key_t key, 
                            safer_block_t block_out)
{   unsigned char a, b, c, d, e, f, g, h, t;
    unsigned int round;

    a = block_in[0]; b = block_in[1]; c = block_in[2]; d = block_in[3];
    e = block_in[4]; f = block_in[5]; g = block_in[6]; h = block_in[7];
    if (SAFER_MAX_NOF_ROUNDS < (round = *key)) round = SAFER_MAX_NOF_ROUNDS;
    key += SAFER_BLOCK_LEN * (1 + 2 * round);
    h ^= *key; g -= *--key; f -= *--key; e ^= *--key;
    d ^= *--key; c -= *--key; b -= *--key; a ^= *--key;
    while (round--)
    {
        t = e; e = b; b = c; c = t; t = f; f = d; d = g; g = t;
        IPHT(a, e); IPHT(b, f); IPHT(c, g); IPHT(d, h);
        IPHT(a, c); IPHT(e, g); IPHT(b, d); IPHT(f, h);
        IPHT(a, b); IPHT(c, d); IPHT(e, f); IPHT(g, h);
        h -= *--key; g ^= *--key; f ^= *--key; e -= *--key;
        d -= *--key; c ^= *--key; b ^= *--key; a -= *--key;
        h = LOG(h) ^ *--key; g = EXP(g) - *--key;
        f = EXP(f) - *--key; e = LOG(e) ^ *--key;
        d = LOG(d) ^ *--key; c = EXP(c) - *--key;
        b = EXP(b) - *--key; a = LOG(a) ^ *--key;
    }
    block_out[0] = a & 0xFF; block_out[1] = b & 0xFF;
    block_out[2] = c & 0xFF; block_out[3] = d & 0xFF;
    block_out[4] = e & 0xFF; block_out[5] = f & 0xFF;
    block_out[6] = g & 0xFF; block_out[7] = h & 0xFF;
} /* Safer_Decrypt_Block */
#endif // USE_SAFER


#ifdef  USE_CAST128
static const u32 cast_sbox1[256] = {
	0x197dc6ca, 0x2d34fb44, 0x317434b3, 0x5f158c11, 
	0xaf42fc97, 0x1b03bb2d, 0xcc70a4ec, 0xdb930fee, 
	0x3076c53b, 0x1530ffdd, 0x73cbb6fc, 0x52611481, 
	0xecf911a6, 0x2aadd664, 0x25765cc3, 0xf58dbcfc, 
	0xa4db00e9, 0x5a7940c2, 0xf2709581, 0xa3f9f83e, 
	0x87fd8303, 0x86955df8, 0xdac96107, 0x7cc4c758, 
	0x657e99f4, 0xdd0feef5, 0xce72c164, 0x40de2a49, 
	0x6e4e42bd, 0x4fc912da, 0xdd79b498, 0x30482f00, 
	0x727d8e5d, 0xbce2d975, 0xf7c03a93, 0x3b10b8a0, 
	0xa2ec5ec3, 0x455b3408, 0x2c675366, 0x5128d416, 
	0xedb9b102, 0xe8121152, 0x6d5c0f10, 0x73908344, 
	0x23d6b717, 0x98299273, 0xb9a14f91, 0xbf56d669, 
	0x95434004, 0x529fa77c, 0x204512e9, 0x076cac45, 
	0x011e6db8, 0x37555e4b, 0xa2388809, 0x6ad11508, 
	0x99391d43, 0x286989f3, 0x408a820f, 0xe9952193, 
	0x3da360b6, 0x24dd5761, 0xe82c1fde, 0x72a9b1f5, 
	0xeb6c36ef, 0x4b80b8b6, 0xad1d4f73, 0x170be43e, 
	0xa585a0f0, 0x7e93bcd3, 0x7c5df2ef, 0xc8cdaa3e, 
	0x8afdbdd8, 0xbcf434d7, 0x57ec4833, 0x93dff316, 
	0x7ab44d88, 0x05b55f92, 0x5cdb325e, 0x7a3fe0c5, 
	0x76ca701f, 0x69c50d35, 0x6e19af41, 0x6cef505b, 
	0x8c30377d, 0xe9255faf, 0x8aa6b00a, 0x69ee63b8, 
	0xbef591a2, 0x74d323e0, 0xb19353ab, 0x814c19ed, 
	0xfc097eae, 0x1ad19b08, 0xf4de8a13, 0xb5fa43e9, 
	0x446cfe72, 0xdb3e97f8, 0x52694453, 0xf4061fbc, 
	0xb82f022d, 0x97eb35be, 0xcc44a179, 0x4e527f66, 
	0x2730a9af, 0x7fe6574c, 0x507d9257, 0xb30e63e8, 
	0xb191e3f9, 0x72311cb2, 0xe006151c, 0x3408f931, 
	0x5642b029, 0x71eb64fe, 0x9bee3ca8, 0xc0520361, 
	0x17511121, 0x9ae55f02, 0x5215d71c, 0x670bb059, 
	0xd3b005f1, 0xcf3dceed, 0x23ab1447, 0x2a030127, 
	0xba6e9c97, 0x0fe5d0af, 0x1081e559, 0xf75bd4cd, 
	0xad6ca715, 0x5adc7539, 0x18a65932, 0xd0f14b4a, 
	0xbbc8645a, 0xc123be9a, 0x2c3a50f3, 0xc4f7459f, 
	0xd474a576, 0x43c879c2, 0x4a0eeb7b, 0xd43dd2ba, 
	0xf87f7979, 0xd0cdd8d1, 0x743009da, 0xeed103ad, 
	0x47c9e134, 0x8801caa7, 0xc9b2ba00, 0x24d5b767, 
	0x9273ebd6, 0x4ca55055, 0x2a830e1e, 0x65180e09, 
	0x087c894f, 0x1aa769ea, 0x95b4e5e3, 0xc2baf872, 
	0x89c4aa80, 0xf4e91537, 0x2c23509f, 0x2aac66b1, 
	0x166b6fa8, 0xea8a546a, 0xcef25e12, 0xadfd77d9, 
	0xbe62b697, 0xfa7b3665, 0x7c21ff7d, 0x4b8d1bb7, 
	0x70b7915d, 0x16ba9c47, 0x349e24af, 0xe47c427d, 
	0x4f5c1fea, 0x4d4995e0, 0x186bec98, 0xa9ba1d0a, 
	0x2841214f, 0x9f373161, 0xf7874778, 0x79487a7e, 
	0x1d94c58b, 0xed7551b9, 0x02f22510, 0x64356cb9, 
	0x2d37fd9e, 0x560113d8, 0x17cca69e, 0x5a71e0cc, 
	0x4829c879, 0xeaed59de, 0x38d6cbe5, 0x6c0df7a6, 
	0x7f6b273a, 0x792842ab, 0x744f6302, 0x89e8a257, 
	0xc00b18c3, 0x24b3bf40, 0xcb17aef6, 0xc122e0ef, 
	0x1dfb9d24, 0xe99ccfbc, 0x2e2f7dc2, 0x04abb24f, 
	0x863ab55b, 0xbad5520f, 0xac95df65, 0x63832676, 
	0x09c8516a, 0x975d982a, 0x355bc4d0, 0xddcb2e84, 
	0xa8b69030, 0x9e35511c, 0xd9605c11, 0x6242b959, 
	0x42f371ed, 0xa16bbed5, 0x89d5783a, 0xf328d706, 
	0x078fd771, 0xcff19e75, 0x5488262a, 0xae5e899a, 
	0xd86adfcd, 0x08d621ed, 0x2a9b78e2, 0x65d3dee5, 
	0xc3a56bf0, 0x5d0b382b, 0x2b0e4e70, 0x37b7b618, 
	0xba3e99fa, 0xbd8ee131, 0x28bfb6e6, 0x25ea2111, 
	0xcc174ccc, 0x28512e2f, 0x30c0b223, 0x2e6c30e2, 
	0xfa409174, 0xae83fed3, 0x63205138, 0x313ed28a, 
	0x23d77af4, 0x4005527f, 0xa1df8313, 0x516f070a, 
	0x77bee64c, 0xfcd559d2, 0xfbed49d6, 0x9bdfcf50, 
	0xd6e4f56a, 0xb4f5e20c, 0x603b9160, 0xe1bf1b7e
};

static const u32 cast_sbox2[256] = {
	0xe9de82e4, 0xb1cb2655, 0xa48773ab, 0xff5fd645, 
	0x0d829c6f, 0x0d7af166, 0x6b6653a6, 0x54a30f5e, 
	0x469d41da, 0x7d727867, 0x36aedf72, 0xde6fd448, 
	0xb3119415, 0x01e29b58, 0x355e073d, 0x7d834511, 
	0x34ed9241, 0xb9ba5a1a, 0x5957dcd9, 0x4f0f53db, 
	0xea223c5d, 0x96fbb6cc, 0x90c74c55, 0x36f40c65, 
	0xc4cf7359, 0x9783ce5e, 0xfc9059c2, 0x414162e0, 
	0xb2c35626, 0xbc8472c1, 0x8cd1020e, 0x70f6655a, 
	0xd431e6e3, 0xf5fec214, 0x317a683b, 0xc3031395, 
	0x1a06118f, 0x63bfcf57, 0x096c6a48, 0x4b795ec0, 
	0x7534e90d, 0xf5e9587a, 0xf6d60745, 0xe75745dc, 
	0x04ca5d7a, 0xab6b9d7e, 0x17985223, 0xa79dd8c7, 
	0xb8c87dc8, 0x75657e51, 0x5dc238e1, 0x9c3b08a3, 
	0x8f2e3af6, 0x74b80c25, 0xb655cb8f, 0xa542e36f, 
	0x7bed9304, 0x977226da, 0x444f0a0d, 0xd2b15b0c, 
	0x9b049802, 0xde85fc6e, 0xe792d57c, 0x23887088, 
	0xdf8349e1, 0x39116ee3, 0xbd5e5ccb, 0x98b740f5, 
	0x387a87a0, 0xc9f48d38, 0xa87170fa, 0x325fad33, 
	0xb5ca814f, 0x7c40387d, 0xc7fd3019, 0xf04fb660, 
	0x568217df, 0x45f49f93, 0x0ae19c19, 0xd2a76b8e, 
	0x2b92494f, 0x310092a8, 0x612da5f8, 0xe977bd7b, 
	0x141b279e, 0x5175428f, 0xedd259b9, 0x1390ba5a, 
	0x32fba2cf, 0x96519e55, 0x8dffaa59, 0x62215418, 
	0x6444d9ef, 0xff96760b, 0x5164a7e9, 0xd61a9bb7, 
	0xcbe59de0, 0x7d341aa2, 0x4941315a, 0x6d6b7d46, 
	0x45ff0cc1, 0x2e394b29, 0x568777ab, 0x29250cb5, 
	0xe4611882, 0xf4a72870, 0x872469ed, 0x09372704, 
	0xb73ad033, 0xee7da1c8, 0xec2be7fe, 0x0db1fe34, 
	0xae7d24c5, 0xfdabc6e0, 0x659911f0, 0x35a37254, 
	0xba172537, 0x3f3188f8, 0x036fe8e2, 0x82ee8144, 
	0xea1ac289, 0x9630f6e0, 0xd59e5ba5, 0xf3914d24, 
	0x4e750bcc, 0x119700b8, 0xbb356a57, 0x88aca6f5, 
	0xb648f0ef, 0xb156b661, 0xc62525ea, 0x321faa96, 
	0x627382e1, 0x847e090a, 0xf48c8d5d, 0x10fb5b27, 
	0x2307b0c5, 0x7c0e0884, 0x574c81b0, 0x123fa898, 
	0x08f38a98, 0x88f6a3ed, 0xde7431e4, 0x38db91ea, 
	0x1147003c, 0xb846ea27, 0x6a048e08, 0x82df272c, 
	0x4f0323d0, 0x1dfece51, 0x39fd760c, 0xf13c594e, 
	0xa128e144, 0x961f5e6b, 0x1d4e0bf0, 0x84013740, 
	0x17b54ca8, 0x33988a56, 0x25f73dc5, 0x3b3eb123, 
	0xb19a54dd, 0xf4795330, 0x52181a7a, 0x07c3d7f6, 
	0x70e807f2, 0xeab3c7eb, 0xa391940f, 0x06c1aa99, 
	0x529d5707, 0xf465e887, 0x1773ba74, 0x2a27192c, 
	0x69bb43ed, 0x227fa502, 0xb1cd8cda, 0x63e524a0, 
	0x9521ecb3, 0x74e10f7e, 0x7e60ea1f, 0xdf0bdcf4, 
	0xe4001068, 0xfbbb14ba, 0x507af536, 0x608a3038, 
	0x5847010f, 0x96feb6e6, 0x66edac4c, 0x1570205c, 
	0xf0e68e75, 0x559904f3, 0x80c80f32, 0xeec0cc51, 
	0xacfdb7dc, 0x389cfff0, 0xde0b0ff9, 0xdb771446, 
	0x8d6c7d13, 0x40f895dd, 0x4197aab0, 0xfd97f91b, 
	0x9234ef4a, 0x7ccbc89a, 0xe8abe248, 0x331e8ac1, 
	0xbb640d41, 0xccf7a737, 0x9307c6cf, 0x9dffb756, 
	0x080cb739, 0x308c23b5, 0x72db5727, 0x2c3781dc, 
	0x7a0c1e01, 0xd9785a23, 0x8608846f, 0xdfd80722, 
	0x1f6510c9, 0x95dd1e71, 0xae9c5c98, 0xa5e02969, 
	0xc926c052, 0x779a8ea0, 0xfa89d290, 0x9152e79f, 
	0xa85f0bdb, 0x7cbf9bbf, 0x6aefe389, 0xa03b4196, 
	0xaad1f233, 0xa64d53be, 0xffaca162, 0xe46d488d, 
	0xc1ca868d, 0xf322b89d, 0xa8c21b1b, 0x4c06fb55, 
	0x1c2cc6a6, 0x6570a95d, 0x855011b5, 0xc8084a0c, 
	0x8bd693b0, 0xfc2757fc, 0x8736c33f, 0x796346a4, 
	0x1ff91baa, 0xb645908c, 0xac851299, 0x3d35de2c, 
	0xc7733074, 0x95bc86fd, 0xf64c0dd3, 0x26501285, 
	0xa366f13e, 0x989b184d, 0x545b940e, 0x44e3f2cd
};

static const u32 cast_sbox3[256] = {
	0xa84f4e0e, 0x56515265, 0x189ac2a3, 0x9f8a3079, 
	0x6bc13c47, 0xffd247bf, 0xfa5d0251, 0xeec30fbf, 
	0x5cb5de79, 0xd5c4f101, 0xf9810808, 0x5b7d840e, 
	0x7a2a2695, 0xe837503d, 0x3626a298, 0x0499ce36, 
	0xc50024a9, 0x280b6562, 0xaf3d0221, 0xeb26bd68, 
	0x5d57e6a7, 0xa6512f90, 0x56c527a4, 0xf0245173, 
	0x131f4eae, 0x4118aea8, 0x2bcee21f, 0x31a4ab97, 
	0x06497b9f, 0x2950d2b8, 0x3c396185, 0xb094ba94, 
	0x36f44d79, 0x4ef9bbb2, 0x7b1496e3, 0x6cf66e9b, 
	0x8311d54b, 0x81144aa6, 0xe771703a, 0x45dad87b, 
	0x1ebe0118, 0x01a09e92, 0x904f107b, 0x5c1e0664, 
	0xd5bd03dd, 0xbead9868, 0x768f54b5, 0xa0d4da36, 
	0xdb3dab8c, 0x982b4637, 0x8a4f5ee9, 0x211b6302, 
	0x0d2e0734, 0xb01bba0f, 0xcb611d05, 0xdfb3a2b7, 
	0x6c8109c5, 0x057cc3b1, 0x4904721b, 0xbadc9675, 
	0xf965c05f, 0x874e916b, 0xf5199b1a, 0xd3674e1c, 
	0xb3ba4cd3, 0x3691150f, 0xddaf6a12, 0x2963adbd, 
	0xbb706d50, 0x13565e9d, 0xe395ee04, 0xacd0b037, 
	0xefa744c6, 0x3d8b4c23, 0x370e18ff, 0x5dcf79ca, 
	0x4140d026, 0x8423df93, 0xa7e706c3, 0x4b2ff736, 
	0xe06a217e, 0x094b380c, 0x6542aa90, 0x66f01aac, 
	0xadf618b0, 0xcad5357e, 0x400ef357, 0xbe42f2fb, 
	0xa6f2c4fc, 0xb9dff8ca, 0x584b0207, 0x34f59053, 
	0xdd702520, 0xd54b611f, 0xadf9c5b0, 0xf62ad394, 
	0x416f4b4e, 0x2f398e5d, 0x20293e52, 0xe6d0dbdf, 
	0xe2cf0655, 0xb5875184, 0xe0ca5cee, 0x04e789f3, 
	0xb1918765, 0x6967e9b4, 0xcdcc2062, 0x5e70eb20, 
	0xbde4bd6e, 0x5aa826ce, 0xe85fb8e0, 0xe6790336, 
	0xe698a851, 0x896b19d1, 0x3f44f658, 0xabe4d046, 
	0x5ccd394d, 0xd48eb1ed, 0xb4bae9b8, 0x9dc1533f, 
	0xf0738f12, 0x6d231ed3, 0x77919102, 0xbd2e8a31, 
	0xc18b8ae1, 0x234920c2, 0x66eaff45, 0x19fd771c, 
	0xdf144aa8, 0x17c1e8aa, 0x83a30282, 0xa43d1af1, 
	0x0a1eaf69, 0x48c9657b, 0xddeecab7, 0x6bfe61bf, 
	0x738aca13, 0x95338745, 0x649a37e6, 0x6f216e86, 
	0x19779ab7, 0x212e6ef9, 0x28b86afe, 0x81c41036, 
	0xfcd52f44, 0xf97bfaa6, 0x1a46420f, 0xe0d987e0, 
	0x0ca45ac9, 0xef484c5c, 0x3956df0a, 0x7c5fa373, 
	0x3ae54a49, 0x128733ec, 0x95d721fe, 0x4657851f, 
	0xb4a6efb1, 0x7247e075, 0x2fca19eb, 0x3dc00c95, 
	0x5cca3913, 0x0f6851f7, 0xe52ec6c1, 0x61aa4813, 
	0x326e486e, 0xda0b6862, 0xd9023891, 0xc205398b, 
	0x44830db2, 0xd21f34d6, 0x0b594f5a, 0x61c1d0ec, 
	0x840a77ff, 0x0794b524, 0x59101c1c, 0x2c0f3c37, 
	0xf1029626, 0x699aec7b, 0xe5599ec7, 0x25ce4d8a, 
	0xac7b7b56, 0xf902c8cb, 0xbef3c56b, 0x5cee04c7, 
	0x8356056f, 0xc6eb69f5, 0xa41eb1f9, 0xcf807ffd, 
	0x98b24472, 0xc035bf28, 0xd7aa4370, 0x5092901d, 
	0xea8f387d, 0xf700bb44, 0x38b89af1, 0x2e167635, 
	0x59cde172, 0x6c4d6b59, 0xd627a66a, 0x290c0247, 
	0x067d4061, 0x0efbd268, 0x911757dd, 0x62725342, 
	0xf09d5448, 0xdd1afd5f, 0x9a78ce29, 0xc75a4837, 
	0x07301d19, 0xd9bacd40, 0xc05bea7e, 0x6ba3f424, 
	0x5b439cd3, 0x03cc533b, 0x229fbbbd, 0x3b7d540b, 
	0xddd7cf96, 0x7a4f8e0e, 0xc35431e5, 0x48a96adb, 
	0x8ccda842, 0x1e337fdb, 0x909a7d16, 0x73553595, 
	0x683437e8, 0xffa81491, 0x9b326e30, 0xeb83b557, 
	0x811c8a77, 0xfe7f7f40, 0xc35b0444, 0x9012ea03, 
	0xd866830f, 0x3ad77ff9, 0x38d56f41, 0x6323c5a8, 
	0x5c313181, 0xa390348a, 0xdae17047, 0x73a56537, 
	0x1d6d94fb, 0x4adabf15, 0xaa5d3636, 0xa098aace, 
	0xfb1abd6f, 0x2d76dfaa, 0xa74ba11f, 0x2a0ca54f, 
	0x17498abc, 0x2e92b417, 0xe1aac1e0, 0xc2d164b9, 
	0x7fd80d03, 0x6c314e8e, 0x497ba7bc, 0xa628c91d
};

static const u32 cast_sbox4[256] = {
	0x67b00a38, 0xebe87e76, 0x9cad11ab, 0x4fc4999d, 
	0xc901cc2f, 0xe04a9d08, 0x8943b21b, 0x68d20f2f, 
	0x52dc5b18, 0x3c167a9b, 0xcc54208e, 0xd77b44b4, 
	0x3032a904, 0xcf7c1521, 0x46ff5d02, 0x8c9f465b, 
	0x5512b5f1, 0x975c7fca, 0x06144979, 0x783c07f5, 
	0xc07c80f1, 0xa6b79764, 0x0cc302f2, 0xb9649690, 
	0x626028f3, 0x0bac8d01, 0x59ec7a7d, 0x2206e43e, 
	0x5adf8ff8, 0xa61b32a0, 0xec90b00b, 0xf033ffde, 
	0x87c8a50f, 0x8705a551, 0xb5cec48b, 0xf4e9c981, 
	0x0c3b8817, 0xbf78d6f5, 0xd486871d, 0x3f2a6135, 
	0xb6283a23, 0x1d76d5ba, 0x39b918a1, 0xc0d5c8ec, 
	0xb7a0aa30, 0xc1ef9262, 0xc5766748, 0x981beca5, 
	0xfda2d850, 0xbce11e1d, 0xb7bd74d0, 0xa5eacf50, 
	0x7b2ec462, 0xfc7e68d9, 0xdf8e507c, 0x0924701e, 
	0x4e358f86, 0x63756098, 0x4ecae919, 0xa3f8d0de, 
	0x58c508bc, 0x20063769, 0xf39f41c8, 0x83460da0, 
	0xa7d04fd5, 0x2411db2c, 0xeeef786a, 0xaa1f0974, 
	0x3e654400, 0x7ea72ef2, 0x2fca5c1e, 0x1762b34b, 
	0x1a75183d, 0xfec740c9, 0x971e0fc5, 0xba4f3c14, 
	0x3d1eaa6d, 0xc4612fa3, 0x54fd708d, 0xa3a672ef, 
	0x9632faae, 0xe086cd70, 0x6856af48, 0xe38877cc, 
	0x35d008d2, 0x3325295e, 0xa339adf5, 0x59e44aac, 
	0x2a09e518, 0xdc5d533f, 0x33a769c4, 0x15dadb8e, 
	0x56bb8061, 0xbbf14c12, 0x0a9fe386, 0x174a2b72, 
	0xc8d8e9ab, 0xd13ef207, 0x17012b5a, 0x50353958, 
	0x709f11f8, 0x3ce677fe, 0x6afd2220, 0xeeba1541, 
	0x7ec1f648, 0xee18aae8, 0x0473f6f8, 0xb4a9bf3c, 
	0xb38daa99, 0xd6d4acd4, 0xe3748ac3, 0xcf221839, 
	0x3ec21cfd, 0x051b6cd2, 0x09ffdbaf, 0x10263f38, 
	0xff835d53, 0x7aebfad3, 0x76f5fa8e, 0xb8b3243a, 
	0x06dd4bbb, 0x352636d6, 0x1884d860, 0x86bcc73e, 
	0x44920815, 0x36fb40db, 0x019e7443, 0xab4e3934, 
	0xe8e18472, 0x7d4b29e2, 0x4022de39, 0x156a794c, 
	0xb2cadde1, 0xfb15b0eb, 0xb530f721, 0xb6f16757, 
	0xc21dd552, 0xcf791507, 0x71d9ee1c, 0xad122364, 
	0x29fbabc6, 0xd9573915, 0x73fb9308, 0xdabeae83, 
	0xc6533f4b, 0x29bf1b25, 0xbb980607, 0x4ed3f794, 
	0xb93591c3, 0xc092ba48, 0x49b04808, 0x0873feb8, 
	0xd2a1a24d, 0x9d0f296d, 0x0d61480b, 0x08adc3de, 
	0x428881ca, 0xb0e65594, 0x189d0601, 0x4e525706, 
	0xf8f92e58, 0x1a5840bd, 0x69438219, 0xcb80a930, 
	0xf4f499d9, 0xc95309e8, 0x0073cc23, 0x8e39c96d, 
	0x2669b36d, 0xafc97016, 0xee3ed53f, 0x977ca79c, 
	0xaf69ab02, 0xdccab656, 0x0273ac4e, 0xe63944cd, 
	0x6ee3519a, 0x4e44b988, 0x6c32326e, 0x8c71af00, 
	0x73e7d634, 0x07498bcd, 0x0c7b9581, 0x5743d846, 
	0xbe7508d0, 0xf6d81c04, 0xf24eb7a7, 0x7a8fcf8e, 
	0x407e097e, 0x3be16a4d, 0x2f9c97ce, 0xd25575d8, 
	0x1801c82f, 0xc6747798, 0x926435f8, 0x70a6e814, 
	0x261e56d2, 0x888242e5, 0x5bb79224, 0x65811b63, 
	0x8ab69187, 0x902aeb35, 0x4b93cd52, 0x90d61bb4, 
	0x25d7ab3e, 0xee3c4287, 0x81fab693, 0x02b5da17, 
	0x067373e8, 0x73d968eb, 0x1ddb6dc6, 0xb92f667c, 
	0x2d991aa4, 0x4d0f4c42, 0xdf36e20b, 0xa703a2d4, 
	0x9a3a6f62, 0x6ea0feab, 0xe82c2642, 0xeb71bb3e, 
	0x4e648123, 0xc6dc6f06, 0x369b289c, 0x6569829a, 
	0x381963f5, 0x63819e73, 0xcb86e9d8, 0x36dc1808, 
	0x684812ca, 0x47b19bd2, 0xa7fa6726, 0x3dc87c79, 
	0xef027091, 0x717b4644, 0xb8f8b476, 0x8a409fec, 
	0xab45ac6b, 0xe1bfcfc8, 0x1071cfd8, 0x1d417f61, 
	0xae039637, 0x977d173e, 0xbe74982d, 0xe7cc1ed8, 
	0xe74b5e15, 0x84b61db7, 0xa2f13084, 0x07c28b52, 
	0x770ec5f5, 0xc789e132, 0xdd0996ee, 0x5d52b7de, 
	0x4c5b0ae7, 0x40d674cf, 0x4d9bba59, 0x096da06c
};

static const u32 cast_sbox5[256] = {
	0x3710c652, 0x7f7fa987, 0x0fc050a3, 0xeffee3c0, 
	0x28406cf7, 0xd2a1e341, 0x183a61d6, 0xe1f20090, 
	0x6804d8b7, 0x9467e326, 0x80374914, 0x537a047a, 
	0x075a2c73, 0xa5b1cb16, 0x47d7f96d, 0x0495cf70, 
	0xe6344759, 0x06ad8911, 0x6dfa8fc1, 0x14436281, 
	0x24a1394b, 0xb62d0038, 0xc2b1ed40, 0x7394dbae, 
	0xc1b10348, 0xc5306d5a, 0x871b13db, 0x22692cd5, 
	0xad559461, 0x13d79297, 0x9bf81f71, 0x20d13528, 
	0xe98c0c95, 0xc0009ee0, 0x0f78f333, 0x8dec2476, 
	0x74464bd3, 0xdddd6153, 0xb18c9e0f, 0x397bebe0, 
	0x5ea3622e, 0x293d1bc2, 0xc33310e7, 0x35ac7974, 
	0x88934093, 0xd4209d5d, 0x246d79da, 0x9051ee04, 
	0x10170514, 0xdfb7e6f2, 0xe43a9ad8, 0x3aba2bbf, 
	0xf83e91a0, 0x39d116b3, 0xe49b92f2, 0x33953f75, 
	0x2fd80547, 0xd28e0d8f, 0x438f6127, 0x8c141a47, 
	0xb6163009, 0xdacedc56, 0xf1160867, 0x3416dc34, 
	0x9cf742d7, 0x21928259, 0x0e3085c2, 0x2bcb663c, 
	0xc15b2bb0, 0xc809ff56, 0x5beeda29, 0x71f3c64f, 
	0x4552eca4, 0xce03437f, 0x072ff7aa, 0x27cffe6e, 
	0x18ec74b3, 0x13906fa4, 0x0203ea47, 0x1c1e0ea8, 
	0x4b0ac3de, 0xb8c152e3, 0x6c6aa5e0, 0x6010e4ed, 
	0xcdbb0904, 0xac841c3e, 0x067547a3, 0x0396924d, 
	0x9e0f0745, 0xffdcbea4, 0x0e03b072, 0xf6be17c9, 
	0xcee7eba2, 0x81b62625, 0x5624f15c, 0x386a7340, 
	0x4e529719, 0x722366b1, 0xfee81841, 0xd9a997e2, 
	0x1d601b9c, 0xc3348d59, 0xf4300752, 0xc97c929f, 
	0x3bf1652a, 0x53d87c1c, 0x4a2bcd7e, 0x09e27458, 
	0xa92697d4, 0x420021ea, 0xef995ba5, 0x98eb1d3c, 
	0x75ed9088, 0x81dacec4, 0xd3aac0f7, 0x86779d2b, 
	0x91486168, 0x1f3822c9, 0x274ffc55, 0xc396e525, 
	0x0d370844, 0x0c296ec9, 0xca770fcd, 0x5059143b, 
	0xd7b8874a, 0x48ae70e4, 0xbc42f941, 0x4caf0b6c, 
	0xf1cddd4c, 0xd3c55a1a, 0xfda1abd1, 0x7788d898, 
	0x6a65fb69, 0xbe600c6c, 0x9e92348b, 0x01f57def, 
	0x22a0efa1, 0xf8ae94b9, 0x8e179441, 0xeb04f952, 
	0x397fbbe4, 0x818ff421, 0xcd3fcc12, 0x24a73cc0, 
	0xa0d05e43, 0x6ae42ba5, 0x5bebda0e, 0xbcdd5759, 
	0x66c5c8bd, 0x92ec3944, 0x4929b0f6, 0x839748fd, 
	0x7b5e0a42, 0x19771efe, 0x85fb6e09, 0xcaf402ad, 
	0xef7923d2, 0xff95cba3, 0x1160e237, 0x40e4a278, 
	0xa328138e, 0x24574f83, 0xfd593e60, 0x2567195e, 
	0xb67ada45, 0xb99c9a6f, 0x37e461b5, 0x597d584f, 
	0x184f6927, 0x8d74cc66, 0xc1136b14, 0xdd276e4c, 
	0xcab8df05, 0xb0ffc678, 0xaac53c8f, 0xa0645b64, 
	0xdac41c0d, 0x33fe9796, 0xd21be506, 0xd2341087, 
	0x3a532011, 0x059f4fce, 0x6af365a7, 0x5398acc5, 
	0xea851c40, 0x36c4be12, 0x417fbc54, 0x249e0f2f, 
	0xf84acf7b, 0xb68d0572, 0x777edb1c, 0x54284983, 
	0x469359c0, 0x85e823ec, 0xfc11d1ff, 0xc3454b04, 
	0xf37fba21, 0xa4c72862, 0xd1469dee, 0x91f6339f, 
	0x0ffef39e, 0x2249f403, 0x050f32e8, 0xbf4ae336, 
	0x5a01f325, 0xef6f98bf, 0x886bbdfd, 0x3c206bf7, 
	0x05a7dac8, 0x0c070377, 0x5a5bf01d, 0xf89bc9c5, 
	0x0fe08876, 0x88434549, 0x8cdd1a59, 0x1398ffad, 
	0x58ac1e3f, 0x43126f37, 0x0ce30ba0, 0x9e390c90, 
	0x000c6a13, 0x6d745f31, 0xdc9dc402, 0x586dd0af, 
	0xf8fe9f03, 0xd67a1745, 0xfcd9638f, 0x71248cb9, 
	0x4f849a0e, 0x9ff3b675, 0x7aa9da07, 0xe97e0fef, 
	0xf5ae7c14, 0xb71f1da0, 0x480b18ab, 0xa16c693f, 
	0xeb5a2645, 0x2ede5af6, 0x65022e6a, 0xb8ed8a8b, 
	0x3f9a9782, 0xe5116f57, 0xd18b0b25, 0x2ef182f2, 
	0xd36df0da, 0xfbf75bd4, 0xada8cf0a, 0xe3995275, 
	0xc7d31f3d, 0x60601f5c, 0xc8685afb, 0xf8d3f902, 
	0x19dd16bc, 0x246caaff, 0x32abbcf7, 0x5ca178bb
};

static const u32 cast_sbox6[256] = {
	0x3710c652, 0x7f7fa987, 0x0fc050a3, 0xeffee3c0, 
	0x28406cf7, 0xd2a1e341, 0x183a61d6, 0xe1f20090, 
	0x6804d8b7, 0x9467e326, 0x80374914, 0x537a047a, 
	0x075a2c73, 0xa5b1cb16, 0x47d7f96d, 0x0495cf70, 
	0xe6344759, 0x06ad8911, 0x6dfa8fc1, 0x14436281, 
	0x24a1394b, 0xb62d0038, 0xc2b1ed40, 0x7394dbae, 
	0xc1b10348, 0xc5306d5a, 0x871b13db, 0x22692cd5, 
	0xad559461, 0x13d79297, 0x9bf81f71, 0x20d13528, 
	0xe98c0c95, 0xc0009ee0, 0x0f78f333, 0x8dec2476, 
	0x74464bd3, 0xdddd6153, 0xb18c9e0f, 0x397bebe0, 
	0x5ea3622e, 0x293d1bc2, 0xc33310e7, 0x35ac7974, 
	0x88934093, 0xd4209d5d, 0x246d79da, 0x9051ee04, 
	0x10170514, 0xdfb7e6f2, 0xe43a9ad8, 0x3aba2bbf, 
	0xf83e91a0, 0x39d116b3, 0xe49b92f2, 0x33953f75, 
	0x2fd80547, 0xd28e0d8f, 0x438f6127, 0x8c141a47, 
	0xb6163009, 0xdacedc56, 0xf1160867, 0x3416dc34, 
	0x9cf742d7, 0x21928259, 0x0e3085c2, 0x2bcb663c, 
	0xc15b2bb0, 0xc809ff56, 0x5beeda29, 0x71f3c64f, 
	0x4552eca4, 0xce03437f, 0x072ff7aa, 0x27cffe6e, 
	0x18ec74b3, 0x13906fa4, 0x0203ea47, 0x1c1e0ea8, 
	0x4b0ac3de, 0xb8c152e3, 0x6c6aa5e0, 0x6010e4ed, 
	0xcdbb0904, 0xac841c3e, 0x067547a3, 0x0396924d, 
	0x9e0f0745, 0xffdcbea4, 0x0e03b072, 0xf6be17c9, 
	0xcee7eba2, 0x81b62625, 0x5624f15c, 0x386a7340, 
	0x4e529719, 0x722366b1, 0xfee81841, 0xd9a997e2, 
	0x1d601b9c, 0xc3348d59, 0xf4300752, 0xc97c929f, 
	0x3bf1652a, 0x53d87c1c, 0x4a2bcd7e, 0x09e27458, 
	0xa92697d4, 0x420021ea, 0xef995ba5, 0x98eb1d3c, 
	0x75ed9088, 0x81dacec4, 0xd3aac0f7, 0x86779d2b, 
	0x91486168, 0x1f3822c9, 0x274ffc55, 0xc396e525, 
	0x0d370844, 0x0c296ec9, 0xca770fcd, 0x5059143b, 
	0xd7b8874a, 0x48ae70e4, 0xbc42f941, 0x4caf0b6c, 
	0xf1cddd4c, 0xd3c55a1a, 0xfda1abd1, 0x7788d898, 
	0x6a65fb69, 0xbe600c6c, 0x9e92348b, 0x01f57def, 
	0x22a0efa1, 0xf8ae94b9, 0x8e179441, 0xeb04f952, 
	0x397fbbe4, 0x818ff421, 0xcd3fcc12, 0x24a73cc0, 
	0xa0d05e43, 0x6ae42ba5, 0x5bebda0e, 0xbcdd5759, 
	0x66c5c8bd, 0x92ec3944, 0x4929b0f6, 0x839748fd, 
	0x7b5e0a42, 0x19771efe, 0x85fb6e09, 0xcaf402ad, 
	0xef7923d2, 0xff95cba3, 0x1160e237, 0x40e4a278, 
	0xa328138e, 0x24574f83, 0xfd593e60, 0x2567195e, 
	0xb67ada45, 0xb99c9a6f, 0x37e461b5, 0x597d584f, 
	0x184f6927, 0x8d74cc66, 0xc1136b14, 0xdd276e4c, 
	0xcab8df05, 0xb0ffc678, 0xaac53c8f, 0xa0645b64, 
	0xdac41c0d, 0x33fe9796, 0xd21be506, 0xd2341087, 
	0x3a532011, 0x059f4fce, 0x6af365a7, 0x5398acc5, 
	0xea851c40, 0x36c4be12, 0x417fbc54, 0x249e0f2f, 
	0xf84acf7b, 0xb68d0572, 0x777edb1c, 0x54284983, 
	0x469359c0, 0x85e823ec, 0xfc11d1ff, 0xc3454b04, 
	0xf37fba21, 0xa4c72862, 0xd1469dee, 0x91f6339f, 
	0x0ffef39e, 0x2249f403, 0x050f32e8, 0xbf4ae336, 
	0x5a01f325, 0xef6f98bf, 0x886bbdfd, 0x3c206bf7, 
	0x05a7dac8, 0x0c070377, 0x5a5bf01d, 0xf89bc9c5, 
	0x0fe08876, 0x88434549, 0x8cdd1a59, 0x1398ffad, 
	0x58ac1e3f, 0x43126f37, 0x0ce30ba0, 0x9e390c90, 
	0x000c6a13, 0x6d745f31, 0xdc9dc402, 0x586dd0af, 
	0xf8fe9f03, 0xd67a1745, 0xfcd9638f, 0x71248cb9, 
	0x4f849a0e, 0x9ff3b675, 0x7aa9da07, 0xe97e0fef, 
	0xf5ae7c14, 0xb71f1da0, 0x480b18ab, 0xa16c693f, 
	0xeb5a2645, 0x2ede5af6, 0x65022e6a, 0xb8ed8a8b, 
	0x3f9a9782, 0xe5116f57, 0xd18b0b25, 0x2ef182f2, 
	0xd36df0da, 0xfbf75bd4, 0xada8cf0a, 0xe3995275, 
	0xc7d31f3d, 0x60601f5c, 0xc8685afb, 0xf8d3f902, 
	0x19dd16bc, 0x246caaff, 0x32abbcf7, 0x5ca178bb
};

static const u32 cast_sbox7[256] = {
	0xf681827c, 0x0405d598, 0x73d3afab, 0x8f384df4, 
	0x86800cdf, 0xc409389a, 0xb7201080, 0x7b021000, 
	0x7e2b6556, 0xfcb96cb0, 0x53196299, 0xcf88b430, 
	0xce62afe2, 0x8c06800a, 0x57afa4c7, 0x8bab5895, 
	0x7646d9b1, 0x75fe8479, 0xb4d1c629, 0xa069cc1e, 
	0x97d6e395, 0xc683780c, 0x89bfc89f, 0x3dc420bb, 
	0x1002dead, 0x7fb54db3, 0xb639ab39, 0x12dc557c, 
	0xf1dbb8da, 0x9092f28f, 0x4b5f7ef8, 0x608f7a62, 
	0x3b4f632b, 0x191c878e, 0x492211da, 0x15df8f7c, 
	0xed600f9f, 0xfb32fca2, 0xaf91a4e1, 0x33cb65aa, 
	0xf72d8a39, 0x450452eb, 0x6dac281d, 0xa9643bfc, 
	0x6987f6f6, 0xe8629757, 0x83547c6c, 0x8898e073, 
	0x339c32d8, 0xf27dbee8, 0x02b8b0d0, 0xcf89871e, 
	0x763e6eee, 0x6524c49d, 0xf8a8d478, 0x6e06fddd, 
	0x118c7b08, 0x4087ba66, 0x4844d924, 0x753f54b0, 
	0x14777856, 0x83877153, 0xff9cce05, 0xe4f59bc8, 
	0x701d55c9, 0x1f223875, 0x1f71931a, 0xbc67c2f4, 
	0x43401260, 0x236ac0bb, 0x96024933, 0xec85c944, 
	0x7f2fbf1b, 0x8f4e4715, 0x773fde80, 0x843fb1b8, 
	0x04ab3dfa, 0x53dfafa4, 0xbf0954f2, 0x84968951, 
	0xf0d2ab0e, 0x800ce757, 0x508faa97, 0xed98411d, 
	0x5596f926, 0x14d4102d, 0x68a1e141, 0xae48daff, 
	0x12062872, 0x015a1819, 0xda6f1720, 0xd78353f4, 
	0x371337e2, 0x676b0128, 0xb3c91e22, 0x597abb2e, 
	0xc5db3677, 0x2429ea6c, 0xe5c00549, 0x420e057b, 
	0xaa301520, 0x4a9393c4, 0x8e73dd94, 0xa44e2eed, 
	0xf821d50d, 0xd8993d40, 0x80c28403, 0x5e1b3874, 
	0xafdf740f, 0xbe4bb7f1, 0xebce2c97, 0x7193223e, 
	0xcd180424, 0x0d9a11b5, 0xbd56a44f, 0xfbb8fc1d, 
	0x340e757e, 0xc4855bae, 0xd89a0d2b, 0xee79b610, 
	0x1390c5dc, 0xd31c86cc, 0x6b7a451b, 0x2ae65138, 
	0x5acf066f, 0x5a5091fd, 0x67f67e30, 0xddf0dc83, 
	0x0a991715, 0x3a3f8c53, 0xba2f7888, 0xe9a637f3, 
	0x011018f0, 0x72bb67dd, 0x76e471e5, 0x5df88387, 
	0x7133faef, 0x12e3237b, 0x9a554b77, 0x39f6bf30, 
	0x4af3cb03, 0x2aa8ce4d, 0x1773f42c, 0x7d91ca1c, 
	0x8a5e6d5b, 0x9a194b24, 0x0b2d9ff6, 0x1ad8b71d, 
	0x1366f0b6, 0x6336a73f, 0x488319f4, 0x1fbb9332, 
	0x141a7247, 0xa4eff37e, 0xfd857416, 0x8c4a507c, 
	0x7d6bc5fb, 0x3e4420c2, 0x1b23cf5d, 0x5175fde9, 
	0x4e5708c4, 0x3f463d49, 0x807efab8, 0x8f4d7a7b, 
	0x68f02bb1, 0x99e43be5, 0x6e650547, 0x15b1e721, 
	0xfa352fd2, 0x6b2e08a6, 0xa4f8f1fa, 0x13d235fb, 
	0xe4170317, 0x9514c69a, 0x4328ddc1, 0x6a8e63fa, 
	0x4794d771, 0x28a77493, 0x590489bd, 0x28e7711d, 
	0xf2ce8bff, 0x13d6f3c0, 0xc87c35dd, 0x5ffc7054, 
	0x15941fa1, 0x66b16121, 0x9f90b202, 0xde9d5ebf, 
	0x90078477, 0x2139b097, 0xcf601f6a, 0xc6eb1d4f, 
	0x8325e962, 0x455cef30, 0x56cd6cf7, 0x15d5bdf3, 
	0xcfd02f81, 0xc01c0efe, 0x56d69998, 0xdd7b4ccb, 
	0x733744b4, 0xb479fed0, 0xbe8bb76d, 0xeeadbcb7, 
	0x8f3b4a1b, 0xf181dee7, 0x7fdda557, 0x668c0cd8, 
	0x04ea30a7, 0xa536ae02, 0xa7db8365, 0x47073c1d, 
	0xe1260647, 0xb2874e51, 0x387541a7, 0x803e5c76, 
	0x161ebd1b, 0x3784dfd4, 0x21bbe00d, 0x31f14df3, 
	0xc3a35304, 0x141d406b, 0x739e7f87, 0x4a613ea5, 
	0xc8e3ca10, 0x4a539127, 0x2c1cee26, 0xbc7cff7b, 
	0x36b02241, 0xf835c207, 0x4e473df9, 0x8624a165, 
	0xfc3969a6, 0xfec3e40b, 0xc81f6de0, 0xc8892273, 
	0x3a6f9120, 0x6cfee534, 0xab827dfc, 0x6289a4b6, 
	0xc120a9cd, 0x33c4c870, 0xf5a27d2c, 0x6526f71c, 
	0xc09e818f, 0x61379ae1, 0xa86e5d70, 0xc06f2998, 
	0x17986a75, 0xf9464c87, 0xb3c62ef8, 0x93554c37, 
	0xe65f1380, 0xf802df30, 0x26cbcf95, 0xbfe64f0a
};

static const u32 cast_sbox8[256] = {
	0xc5f24ea6, 0xa99c01a8, 0xe6e6fea3, 0x2f72a628, 
	0xe4c0abb7, 0xc6717ee3, 0x4606c04b, 0xf5211071, 
	0x7443e2f5, 0x540be55a, 0x16ec9b2f, 0x4b8674f7, 
	0x857b3261, 0x634b45ff, 0x58774f31, 0x13a0d0ba, 
	0x07686b09, 0xd43f9ec1, 0x1bb70d71, 0x4c7026ab, 
	0x0a0b9def, 0xc6eae1d0, 0x4fbca3ed, 0xf70565c8, 
	0x6f53b8f2, 0x39492d0c, 0xe4673397, 0x133e9e14, 
	0x4550cd33, 0x0d5d5276, 0xfbc7cd7e, 0xa02ec0ac, 
	0x9d13cbb1, 0x5317702d, 0x83dc4f82, 0xaec2ea61, 
	0x558bc26b, 0x199687f1, 0x8c96cbc4, 0x2d1cff54, 
	0x9fa8b344, 0x52cb9803, 0xf6162043, 0x1e2bfc84, 
	0x3a7a9c59, 0xfba49241, 0xe24b8fff, 0x70eff3e2, 
	0x56017f9c, 0x154385cd, 0x3f25d6d8, 0x5358e26c, 
	0xf44e3b1c, 0xa1877267, 0x0dc417ee, 0x9877cc34, 
	0xf330f1c9, 0xbe80584d, 0x4c195132, 0x5d4b9e29, 
	0x73d7afa3, 0x2d3f2751, 0x0d0384b3, 0x94d46a5c, 
	0x643457cb, 0x1ca3ef92, 0x2fc2a161, 0x3d132ebb, 
	0xc645f910, 0x7dcc9010, 0xc226b74d, 0x5616dd48, 
	0xaa0c7392, 0x4f8a4bcb, 0xd740c666, 0xe1bf7402, 
	0xff790741, 0x931eefa4, 0x6c1fbebc, 0xed1d1509, 
	0xb6aa743e, 0x57467cba, 0x5393b03f, 0x6a21af3e, 
	0xed81ea48, 0x8d34030d, 0xcbdc9ae0, 0x49e92290, 
	0x961d499f, 0x24d8838e, 0xb5bb6fdd, 0xa8679e3f, 
	0xa05e9223, 0x4d20fc3b, 0x0f5f3cf8, 0x799b04fb, 
	0x3b55d4d5, 0xd62e5e16, 0xdbb8f241, 0xcb7363f5, 
	0x48f01fc4, 0xd1e1a93f, 0x18b6b2d6, 0x8f01bb3c, 
	0xb66144e0, 0x4d59fe74, 0xc77a5b89, 0xb454fc90, 
	0xa5786139, 0x3b773c07, 0xe7e3fe79, 0x5a4c3731, 
	0x054388c0, 0x994a63b7, 0x87018996, 0x61f96b00, 
	0xd6b48874, 0x69d29494, 0x9ae40ef1, 0xf96c880c, 
	0x29ea8265, 0xaa1fbebe, 0x1d6d8c79, 0xf3749e35, 
	0xedd57593, 0x6c02c106, 0x02abf33e, 0x6e41aeab, 
	0x136661ef, 0x90bacd9b, 0x789e5420, 0x5ac3a74f, 
	0xb9bb4678, 0x3507b34d, 0x5f46ae5f, 0xa8fb991f, 
	0xc1b6043e, 0x4b19a13d, 0xa7a4f1ac, 0x77e8742d, 
	0x5a77dc22, 0xd2d08959, 0x61b72d36, 0xc68a5959, 
	0x54dc8d52, 0xcb5d5ba3, 0xac7f63fd, 0x78d227c1, 
	0xd0f737b0, 0x457f253b, 0x58ec82f2, 0xaadeee77, 
	0xbdc7db4b, 0x2057e9ff, 0x751f9a14, 0x4e909e4a, 
	0x1b5c6704, 0x7cf396e1, 0x04f7ab73, 0x53f7485b, 
	0xea87edf9, 0x4a353c00, 0x1484a60f, 0xd914eb98, 
	0x2a766c2c, 0x893ccc6c, 0x95d6a9d9, 0xd1f67703, 
	0xec1bd58c, 0x49e854f5, 0x88de86cf, 0x497cfcab, 
	0x0f76361a, 0x6a4ad6bc, 0xfb8b6df3, 0x23b97b80, 
	0xb37591e4, 0x0d5142a0, 0xc0ed3c55, 0x8faae393, 
	0xc93ad6ec, 0x112db6d1, 0x16f4f5f3, 0x5b4144d3, 
	0x40a41311, 0xa6ae1430, 0xdec1b7bf, 0x89ad9e50, 
	0x48d34a74, 0x9cd56bcc, 0x164363b8, 0x48bee2fa, 
	0xb1a77a13, 0x04b0ab84, 0xb07a07fe, 0x68742fd2, 
	0x9c3193d0, 0xed51d58b, 0xdb669552, 0x09e055f7, 
	0xf77095db, 0x37a807ae, 0x68f82cf3, 0x1c117439, 
	0xc574a112, 0x02a3230f, 0x764f9cb1, 0x90e79db8, 
	0x031e9677, 0x4f6439ad, 0xf45b16cc, 0x9583af65, 
	0xb27d8418, 0xfcca4768, 0xd50c79f4, 0xfcc3aa4f, 
	0xe3816ce8, 0x1ce64f60, 0x4673c56a, 0xd4b99e56, 
	0x755a3ce4, 0xbcb63096, 0x199f1a0d, 0x2d648caa, 
	0x88c8f62e, 0xcd4c1a09, 0x6d6059dd, 0xf7c5632c, 
	0x1dfcb985, 0x4077ee99, 0x22f691db, 0x32ea33da, 
	0x03d56629, 0x3467ba67, 0x5822b216, 0xefa5fcc7, 
	0x7a630c0a, 0xaa1d7062, 0xf013dc8e, 0x0d26bfd0, 
	0x52b7ab09, 0x8068209a, 0x19c9e023, 0x9c5b6b26, 
	0xacb02345, 0xd878d80f, 0xa314ecf6, 0xad3600aa, 
	0x766ea4be, 0x913d7aa1, 0xae25e205, 0x2ed69e6b, 
	0xb3c11f54, 0xdca80571, 0x1bead242, 0x112b265a
};


/* Macros to access 8-bit bytes out of a 32-bit word */
#define U8a(x) ( (u8) (x>>24) )
#define U8b(x) ( (u8) ((x>>16)&255) )
#define U8c(x) ( (u8) ((x>>8)&255) )
#define U8d(x) ( (u8) ((x)&255) )

/* Circular left shift */
#ifndef USE_RMD128
#define ROL(x, n) ( ((x)<<(n)) | ((x)>>(32-(n))) )
#endif 
  
/* CAST-128 uses three different round functions */
#define F1_CAST128(l, r, i) \
	t = ROL(key->xkey[i] + r, key->xkey[i+16]); \
	l ^= ((cast_sbox1[U8a(t)] ^ cast_sbox2[U8b(t)]) - \
	 cast_sbox3[U8c(t)]) + cast_sbox4[U8d(t)];
#define F2_CAST128(l, r, i) \
	t = ROL(key->xkey[i] ^ r, key->xkey[i+16]); \
	l ^= ((cast_sbox1[U8a(t)] - cast_sbox2[U8b(t)]) + \
	 cast_sbox3[U8c(t)]) ^ cast_sbox4[U8d(t)];
#define F3_CAST128(l, r, i) \
	t = ROL(key->xkey[i] - r, key->xkey[i+16]); \
	l ^= ((cast_sbox1[U8a(t)] + cast_sbox2[U8b(t)]) ^ \
	 cast_sbox3[U8c(t)]) - cast_sbox4[U8d(t)];


/***** Encryption Function *****/

void cast_encrypt(cast_key* key, u8* inblock, u8* outblock)
{
    u32 t, l, r;

	/* Get inblock into l,r */
	l = ((u32)inblock[0] << 24) | ((u32)inblock[1] << 16) |
	 ((u32)inblock[2] << 8) | (u32)inblock[3];
	r = ((u32)inblock[4] << 24) | ((u32)inblock[5] << 16) |
	 ((u32)inblock[6] << 8) | (u32)inblock[7];
	/* Do the work */
	F1_CAST128(l, r,  0);
	F2_CAST128(r, l,  1);
	F3_CAST128(l, r,  2);
	F1_CAST128(r, l,  3);
	F2_CAST128(l, r,  4);
	F3_CAST128(r, l,  5);
	F1_CAST128(l, r,  6);
	F2_CAST128(r, l,  7);
	F3_CAST128(l, r,  8);
	F1_CAST128(r, l,  9);
	F2_CAST128(l, r, 10);
	F3_CAST128(r, l, 11);
	/* Only do full 16 rounds if key length > 80 bits */
	if (key->rounds > 12) {
		F1_CAST128(l, r, 12);
		F2_CAST128(r, l, 13);
		F3_CAST128(l, r, 14);
		F1_CAST128(r, l, 15);
	}
	/* Put l,r into outblock */
	outblock[0] = U8a(r);
	outblock[1] = U8b(r);
	outblock[2] = U8c(r);
	outblock[3] = U8d(r);
	outblock[4] = U8a(l);
	outblock[5] = U8b(l);
	outblock[6] = U8c(l);
	outblock[7] = U8d(l);
	/* Wipe clean */
	t = l = r = 0;
}


/***** Decryption Function *****/

void cast_decrypt(cast_key* key, u8* inblock, u8* outblock)
{
    u32 t, l, r;

	/* Get inblock into l,r */
	r = ((u32)inblock[0] << 24) | ((u32)inblock[1] << 16) |
	 ((u32)inblock[2] << 8) | (u32)inblock[3];
	l = ((u32)inblock[4] << 24) | ((u32)inblock[5] << 16) |
	 ((u32)inblock[6] << 8) | (u32)inblock[7];
	/* Do the work */
	/* Only do full 16 rounds if key length > 80 bits */
	if (key->rounds > 12) {
		F1_CAST128(r, l, 15);
		F3_CAST128(l, r, 14);
		F2_CAST128(r, l, 13);
		F1_CAST128(l, r, 12);
	}
	F3_CAST128(r, l, 11);
	F2_CAST128(l, r, 10);
	F1_CAST128(r, l,  9);
	F3_CAST128(l, r,  8);
	F2_CAST128(r, l,  7);
	F1_CAST128(l, r,  6);
	F3_CAST128(r, l,  5);
	F2_CAST128(l, r,  4);
	F1_CAST128(r, l,  3);
	F3_CAST128(l, r,  2);
	F2_CAST128(r, l,  1);
	F1_CAST128(l, r,  0);
	/* Put l,r into outblock */
	outblock[0] = U8a(l);
	outblock[1] = U8b(l);
	outblock[2] = U8c(l);
	outblock[3] = U8d(l);
	outblock[4] = U8a(r);
	outblock[5] = U8b(r);
	outblock[6] = U8c(r);
	outblock[7] = U8d(r);
	/* Wipe clean */
	t = l = r = 0;
}


/***** Key Schedual *****/

void cast_setkey(cast_key* key, u8* rawkey, int keybytes)
{
    u32 t[4], z[4], x[4];
    int i;

	/* Set number of rounds to 12 or 16, depending on key length */
	key->rounds = (keybytes <= 10 ? 12 : 16);

	/* Copy key to workspace x */
	for (i = 0; i < 4; i++) {
		x[i] = 0;
		if ((i*4+0) < keybytes) x[i] = (u32)rawkey[i*4+0] << 24;
		if ((i*4+1) < keybytes) x[i] |= (u32)rawkey[i*4+1] << 16;
		if ((i*4+2) < keybytes) x[i] |= (u32)rawkey[i*4+2] << 8;
		if ((i*4+3) < keybytes) x[i] |= (u32)rawkey[i*4+3];
	}
	/* Generate 32 subkeys, four at a time */
	for (i = 0; i < 32; i+=4) {
		switch (i & 4) {
		 case 0:
			t[0] = z[0] = x[0] ^ cast_sbox5[U8b(x[3])] ^
			 cast_sbox6[U8d(x[3])] ^ cast_sbox7[U8a(x[3])] ^
			 cast_sbox8[U8c(x[3])] ^ cast_sbox7[U8a(x[2])];
			t[1] = z[1] = x[2] ^ cast_sbox5[U8a(z[0])] ^
			 cast_sbox6[U8c(z[0])] ^ cast_sbox7[U8b(z[0])] ^
			 cast_sbox8[U8d(z[0])] ^ cast_sbox8[U8c(x[2])];
			t[2] = z[2] = x[3] ^ cast_sbox5[U8d(z[1])] ^
			 cast_sbox6[U8c(z[1])] ^ cast_sbox7[U8b(z[1])] ^
			 cast_sbox8[U8a(z[1])] ^ cast_sbox5[U8b(x[2])];
			t[3] = z[3] = x[1] ^ cast_sbox5[U8c(z[2])] ^
			 cast_sbox6[U8b(z[2])] ^ cast_sbox7[U8d(z[2])] ^
			 cast_sbox8[U8a(z[2])] ^ cast_sbox6[U8d(x[2])];
			break;
		 case 4:
			t[0] = x[0] = z[2] ^ cast_sbox5[U8b(z[1])] ^
			 cast_sbox6[U8d(z[1])] ^ cast_sbox7[U8a(z[1])] ^
			 cast_sbox8[U8c(z[1])] ^ cast_sbox7[U8a(z[0])];
			t[1] = x[1] = z[0] ^ cast_sbox5[U8a(x[0])] ^
			 cast_sbox6[U8c(x[0])] ^ cast_sbox7[U8b(x[0])] ^
			 cast_sbox8[U8d(x[0])] ^ cast_sbox8[U8c(z[0])];
			t[2] = x[2] = z[1] ^ cast_sbox5[U8d(x[1])] ^
			 cast_sbox6[U8c(x[1])] ^ cast_sbox7[U8b(x[1])] ^
			 cast_sbox8[U8a(x[1])] ^ cast_sbox5[U8b(z[0])];
			t[3] = x[3] = z[3] ^ cast_sbox5[U8c(x[2])] ^
			 cast_sbox6[U8b(x[2])] ^ cast_sbox7[U8d(x[2])] ^
			 cast_sbox8[U8a(x[2])] ^ cast_sbox6[U8d(z[0])];
			break;
		}
		switch (i & 12) {
		 case 0:
		 case 12:
			key->xkey[i+0] = cast_sbox5[U8a(t[2])] ^ cast_sbox6[U8b(t[2])] ^
			 cast_sbox7[U8d(t[1])] ^ cast_sbox8[U8c(t[1])];
			key->xkey[i+1] = cast_sbox5[U8c(t[2])] ^ cast_sbox6[U8d(t[2])] ^
			 cast_sbox7[U8b(t[1])] ^ cast_sbox8[U8a(t[1])];
			key->xkey[i+2] = cast_sbox5[U8a(t[3])] ^ cast_sbox6[U8b(t[3])] ^
			 cast_sbox7[U8d(t[0])] ^ cast_sbox8[U8c(t[0])];
			key->xkey[i+3] = cast_sbox5[U8c(t[3])] ^ cast_sbox6[U8d(t[3])] ^
			 cast_sbox7[U8b(t[0])] ^ cast_sbox8[U8a(t[0])];
			break;
		 case 4:
		 case 8:
			key->xkey[i+0] = cast_sbox5[U8d(t[0])] ^ cast_sbox6[U8c(t[0])] ^
			 cast_sbox7[U8a(t[3])] ^ cast_sbox8[U8b(t[3])];
			key->xkey[i+1] = cast_sbox5[U8b(t[0])] ^ cast_sbox6[U8a(t[0])] ^
			 cast_sbox7[U8c(t[3])] ^ cast_sbox8[U8d(t[3])];
			key->xkey[i+2] = cast_sbox5[U8d(t[1])] ^ cast_sbox6[U8c(t[1])] ^
			 cast_sbox7[U8a(t[2])] ^ cast_sbox8[U8b(t[2])];
			key->xkey[i+3] = cast_sbox5[U8b(t[1])] ^ cast_sbox6[U8a(t[1])] ^
			 cast_sbox7[U8c(t[2])] ^ cast_sbox8[U8d(t[2])];
			break;
		}
		switch (i & 12) {
		 case 0:
			key->xkey[i+0] ^= cast_sbox5[U8c(z[0])];
			key->xkey[i+1] ^= cast_sbox6[U8c(z[1])];
			key->xkey[i+2] ^= cast_sbox7[U8b(z[2])];
			key->xkey[i+3] ^= cast_sbox8[U8a(z[3])];
			break;
		 case 4:
			key->xkey[i+0] ^= cast_sbox5[U8a(x[2])];
			key->xkey[i+1] ^= cast_sbox6[U8b(x[3])];
			key->xkey[i+2] ^= cast_sbox7[U8d(x[0])];
			key->xkey[i+3] ^= cast_sbox8[U8d(x[1])];
			break;
		 case 8:
			key->xkey[i+0] ^= cast_sbox5[U8b(z[2])];
			key->xkey[i+1] ^= cast_sbox6[U8a(z[3])];
			key->xkey[i+2] ^= cast_sbox7[U8c(z[0])];
			key->xkey[i+3] ^= cast_sbox8[U8c(z[1])];
			break;
		 case 12:
			key->xkey[i+0] ^= cast_sbox5[U8d(x[0])];
			key->xkey[i+1] ^= cast_sbox6[U8d(x[1])];
			key->xkey[i+2] ^= cast_sbox7[U8a(x[2])];
			key->xkey[i+3] ^= cast_sbox8[U8b(x[3])];
			break;
		}
		if (i >= 16) {
			key->xkey[i+0] &= 31;
			key->xkey[i+1] &= 31;
			key->xkey[i+2] &= 31;
			key->xkey[i+3] &= 31;
		}
	}
	/* Wipe clean */
	for (i = 0; i < 4; i++) {
		t[i] = x[i] = z[i] = 0;
	}
}
#endif // USE_CAST128

#ifdef USE_CRYPTON

#  include <stdlib.h>
#  pragma intrinsic(_lrotr,_lrotl)
#  define rotr(x,n) _lrotr(x,n)
#  define rotl(x,n) _lrotl(x,n)

/* Invert byte order in a 32 bit variable                           */
#define bswap(x)    (rotl(x, 8) & 0x00ff00ff | rotr(x, 8) & 0xff00ff00)
/* Extract byte from a 32 bit quantity (little endian notation)     */ 
#define byte(x,n)   ((u1byte)((x) >> (8 * n)))

#define gamma_tau(x,b,m,p,q)                        \
        (x) = (((u4byte)s_box[p][byte(b[0],m)]  ) | \
        ((u4byte)s_box[q][byte(b[1],m)] <<  8) | \
        ((u4byte)s_box[p][byte(b[2],m)] << 16) | \
        ((u4byte)s_box[q][byte(b[3],m)] << 24))

#define ma_0    0x3fcff3fc
#define ma_1    0xfc3fcff3
#define ma_2    0xf3fc3fcf
#define ma_3    0xcff3fc3f

#define mb_0    0xcffccffc
#define mb_1    0xf33ff33f
#define mb_2    0xfccffccf
#define mb_3    0x3ff33ff3

#define pi(b,n0,n1,n2,n3)       \
    (((b)[0] & ma_##n0) ^       \
     ((b)[1] & ma_##n1) ^       \
     ((b)[2] & ma_##n2) ^       \
     ((b)[3] & ma_##n3))

#define phi_n(x,n0,n1,n2,n3)    \
    (     (x)      & mb_##n0) ^ \
    (rotl((x),  8) & mb_##n1) ^ \
    (rotl((x), 16) & mb_##n2) ^ \
    (rotl((x), 24) & mb_##n3)

#define phi_00(x)   phi_n(x,0,1,2,3)
#define phi_01(x)   phi_n(x,3,0,1,2)
#define phi_02(x)   phi_n(x,2,3,0,1)
#define phi_03(x)   phi_n(x,1,2,3,0)

#define phi_10(x)   phi_n(x,3,0,1,2)
#define phi_11(x)   phi_n(x,2,3,0,1)
#define phi_12(x)   phi_n(x,1,2,3,0)
#define phi_13(x)   phi_n(x,0,1,2,3)

#define phi0(x,y)               \
    (y)[0] = phi_00((x)[0]);    \
    (y)[1] = phi_01((x)[1]);    \
    (y)[2] = phi_02((x)[2]);    \
    (y)[3] = phi_03((x)[3])

#define phi1(x,y)               \
    (y)[0] = phi_10((x)[0]);    \
    (y)[1] = phi_11((x)[1]);    \
    (y)[2] = phi_12((x)[2]);    \
    (y)[3] = phi_13((x)[3])

u1byte p_box[3][16] = 
{   { 15,  9,  6,  8,  9,  9,  4, 12,  6,  2,  6, 10,  1,  3,  5, 15 },
    { 10, 15,  4,  7,  5,  2, 14,  6,  9,  3, 12,  8, 13,  1, 11,  0 },
    {  0,  4,  8,  4,  2, 15,  8, 13,  1,  1, 15,  7,  2, 11, 14, 15 }
};

u4byte  tab_gen = 0;
u1byte  s_box[2][256];
u4byte  s_tab[4][256];

u4byte l_key[104];
u4byte *e_key = l_key + 52;
u4byte *d_key = l_key;

// OFFSET: 0x0077E6A0
// FUNCTION: fn_22993
void gen_tab(void)
{   u4byte  i, xl, xr, yl, yr;

    for(i = 0; i < 256; ++i)
    {
        xl = (i & 0xf0) >> 4; xr = i & 15;

        yr = xr ^ p_box[1][xl ^ p_box[0][xr]];
        yl = xl ^ p_box[0][xr] ^ p_box[2][yr];

        yr |= (yl << 4); s_box[0][i] = (u1byte)yr; s_box[1][yr] = (u1byte)i;

        xr = yr * 0x01010101; xl = i * 0x01010101;

        s_tab[0][ i] = xr & 0x3fcff3fc;
        s_tab[1][yr] = xl & 0xfc3fcff3;
        s_tab[2][ i] = xr & 0xf3fc3fcf;
        s_tab[3][yr] = xl & 0xcff3fc3f;
    }
};

/* initialise the key schedule from the user supplied key   */

u4byte  kp[4] = { 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f };
u4byte  kq[4] = { 0x9b05688c, 0x1f83d9ab, 0x5be0cd19, 0xcbbb9d5d };

#define h0_block(n,r0,r1)                           \
    e_key[4 * n +  8] = rotl(e_key[4 * n + 0], r0); \
    e_key[4 * n +  9] = rc ^ e_key[4 * n + 1];      \
    e_key[4 * n + 10] = rotl(e_key[4 * n + 2], r1); \
    e_key[4 * n + 11] = rc ^ e_key[4 * n + 3]

#define h1_block(n,r0,r1)                           \
    e_key[4 * n +  8] = rc ^ e_key[4 * n + 0];      \
    e_key[4 * n +  9] = rotl(e_key[4 * n + 1], r0); \
    e_key[4 * n + 10] = rc ^ e_key[4 * n + 2];      \
    e_key[4 * n + 11] = rotl(e_key[4 * n + 3], r1)

// OFFSET: 0x0077DAEB
// FUNCTION: fn_22992
u4byte *crypton_set_key(const u4byte in_key[], const u4byte key_len)
{   u4byte  i, rc, t0, t1, tmp[4];

    if(!tab_gen)
    {
        gen_tab(); tab_gen = 1;
    }

    e_key[2] = e_key[3] = e_key[6] = e_key[7] = 0;

    switch((key_len + 63) / 64)
    {
    case 4: e_key[3] = in_key[6]; e_key[7] = in_key[7];
    case 3: e_key[2] = in_key[4]; e_key[6] = in_key[5];
    case 2: e_key[0] = in_key[0]; e_key[4] = in_key[1];
            e_key[1] = in_key[2]; e_key[5] = in_key[3];
    }

    tmp[0] = pi(e_key, 0, 1, 2, 3) ^ kp[0];
    tmp[1] = pi(e_key, 1, 2, 3, 0) ^ kp[1];
    tmp[2] = pi(e_key, 2, 3, 0, 1) ^ kp[2];
    tmp[3] = pi(e_key, 3, 0, 1, 2) ^ kp[3];
    
    gamma_tau(e_key[0], tmp, 0, 0, 1); 
    gamma_tau(e_key[1], tmp, 1, 1, 0);
    gamma_tau(e_key[2], tmp, 2, 0, 1); 
    gamma_tau(e_key[3], tmp, 3, 1, 0);

    tmp[0] = pi(e_key + 4, 1, 2, 3, 0) ^ kq[0]; 
    tmp[1] = pi(e_key + 4, 2, 3, 0, 1) ^ kq[1];
    tmp[2] = pi(e_key + 4, 3, 0, 1, 2) ^ kq[2]; 
    tmp[3] = pi(e_key + 4, 0, 1, 2, 3) ^ kq[3];

    gamma_tau(e_key[4], tmp, 0, 1, 0); 
    gamma_tau(e_key[5], tmp, 1, 0, 1);
    gamma_tau(e_key[6], tmp, 2, 1, 0); 
    gamma_tau(e_key[7], tmp, 3, 0, 1);

    t0 = e_key[0] ^ e_key[1] ^ e_key[2] ^ e_key[3];
    t1 = e_key[4] ^ e_key[5] ^ e_key[6] ^ e_key[7];
    
    e_key[0] ^= t1; e_key[1] ^= t1;
    e_key[2] ^= t1; e_key[3] ^= t1;
    e_key[4] ^= t0; e_key[5] ^= t0;
    e_key[6] ^= t0; e_key[7] ^= t0;

    rc = 0x01010101; 
    h0_block( 0,  8, 16); h1_block(1, 16, 24); rc <<= 1;
    h1_block( 2, 24,  8); h0_block(3,  8, 16); rc <<= 1;
    h0_block( 4, 16, 24); h1_block(5, 24,  8); rc <<= 1;
    h1_block( 6,  8, 16); h0_block(7, 16, 24); rc <<= 1;
    h0_block( 8, 24,  8); h1_block(9,  8, 16); rc <<= 1;
    h1_block(10, 16, 24);

    for(i = 0; i < 13; ++i)
    {
        if(i & 1)
        {
            phi0(e_key + 4 * i, d_key + 48 - 4 * i);
        }
        else
        {
            phi1(e_key + 4 * i, d_key + 48 - 4 * i);
        }
    }

    phi1(d_key + 48, d_key + 48);
    phi1(e_key + 48, e_key + 48);

    return l_key;
};

/* encrypt a block of text  */

#define fr0(i,k)                                    \
    b1[i] = s_tab[ (i)         ][byte(b0[0],i)] ^   \
            s_tab[((i) + 1) & 3][byte(b0[1],i)] ^   \
            s_tab[((i) + 2) & 3][byte(b0[2],i)] ^   \
            s_tab[((i) + 3) & 3][byte(b0[3],i)] ^ (k)

#define fr1(i,k)                                    \
    b0[i] = s_tab[((i) + 1) & 3][byte(b1[0],i)] ^   \
            s_tab[((i) + 2) & 3][byte(b1[1],i)] ^   \
            s_tab[((i) + 3) & 3][byte(b1[2],i)] ^   \
            s_tab[(i)          ][byte(b1[3],i)] ^ (k)

#define f0_rnd(kp)                  \
    fr0(0,(kp)[0]); fr0(1,(kp)[1]); \
    fr0(2,(kp)[2]); fr0(3,(kp)[3])

#define f1_rnd(kp)                  \
    fr1(0,(kp)[0]); fr1(1,(kp)[1]); \
    fr1(2,(kp)[2]); fr1(3,(kp)[3])

void crypton_encrypt(const u4byte in_blk[4], u4byte out_blk[4])
{   u4byte  b0[4], b1[4];

    b0[0] = in_blk[0] ^ e_key[0];
    b0[1] = in_blk[1] ^ e_key[1];
    b0[2] = in_blk[2] ^ e_key[2];
    b0[3] = in_blk[3] ^ e_key[3];

    f0_rnd(e_key +  4); f1_rnd(e_key +  8);
    f0_rnd(e_key + 12); f1_rnd(e_key + 16);
    f0_rnd(e_key + 20); f1_rnd(e_key + 24);
    f0_rnd(e_key + 28); f1_rnd(e_key + 32);
    f0_rnd(e_key + 36); f1_rnd(e_key + 40);
    f0_rnd(e_key + 44);

    gamma_tau(b0[0], b1, 0, 1, 0); 
    gamma_tau(b0[1], b1, 1, 0, 1); 
    gamma_tau(b0[2], b1, 2, 1, 0); 
    gamma_tau(b0[3], b1, 3, 0, 1);

    out_blk[0] = b0[0] ^ e_key[48]; 
    out_blk[1] = b0[1] ^ e_key[49];
    out_blk[2] = b0[2] ^ e_key[50]; 
    out_blk[3] = b0[3] ^ e_key[51];
};

/* decrypt a block of text  */

// OFFSET: 0x0077CE90
// FUNCTION: fn_22991
void crypton_decrypt(const u4byte in_blk[4], u4byte out_blk[4])
{   u4byte  b0[4], b1[4];

    b0[0] = in_blk[0] ^ d_key[0];
    b0[1] = in_blk[1] ^ d_key[1];
    b0[2] = in_blk[2] ^ d_key[2];
    b0[3] = in_blk[3] ^ d_key[3];

    f0_rnd(d_key +  4); f1_rnd(d_key +  8);
    f0_rnd(d_key + 12); f1_rnd(d_key + 16);
    f0_rnd(d_key + 20); f1_rnd(d_key + 24);
    f0_rnd(d_key + 28); f1_rnd(d_key + 32);
    f0_rnd(d_key + 36); f1_rnd(d_key + 40);
    f0_rnd(d_key + 44);

    gamma_tau(b0[0], b1, 0, 1, 0); 
    gamma_tau(b0[1], b1, 1, 0, 1); 
    gamma_tau(b0[2], b1, 2, 1, 0); 
    gamma_tau(b0[3], b1, 3, 0, 1);
    
    out_blk[0] = b0[0] ^ d_key[48]; 
    out_blk[1] = b0[1] ^ d_key[49];
    out_blk[2] = b0[2] ^ d_key[50]; 
    out_blk[3] = b0[3] ^ d_key[51];
};

#endif // USE_CRYPTON

#ifdef USE_TURTLE
/* 
* turtle.c 
* Matt Blaze, September, 1996 
* 
* This is the basic turtle/hare cipher reference implementation 
* with a simple key schedule. 
* 
* Turtle blocksize can be any power of two words >= 4; 
* the wordsize is hardcoded in turtle.h. 8 bits is the default. 
* 
* This code turtle encrypts 8­word blocks on a p100 at about 3Mbps. It 
* can probably be made a couple times faster by unrolling the recursive 
* calls. Hare runs at about 9Mbps. 
*/ 
static int r; 
static int r_turtle_encrypt(TURTLEWORD *in,TURTLEWORD *out,int n,TK *key);
static void keyperm(TURTLEWORD sbox[][NTURTLEWORDS],TURTLEWORD* key,int len,int n);
/* 
* Basic turtle encrypt 
* (encrypts blk in place) 
*/ 
int turtle_encrypt(TURTLEWORD *blk,TK *key) 
{
    int nn, i; 
    TURTLEWORD buf[TURTLEMAXN]; 

    if ((key==NULL) || (blk==NULL)) 
        return -1;
    r=0; 
    nn=key->n/2; 
    r_turtle_encrypt(&(blk[0]),buf,nn,key); 

    for (i=0; i<nn; i++) 
        blk[i+nn] ^= buf[i]; 
    r_turtle_encrypt(&(blk[nn]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i] ^= buf[i]; 
    r_turtle_encrypt(&(blk[0]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i+nn] ^= buf[i]; 
    r_turtle_encrypt(&(blk[nn]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i] ^= buf[i]; 
    return 0; 
}

/* 
* Basic turtle decrypt 
* (decrypts blk in place) 
*/ 
int turtle_decrypt(TURTLEWORD *blk,TK *key) 
{
    int nn, i, rr; 
    unsigned char buf[TURTLEMAXN]; 
    if ((key==NULL) || (blk==NULL)) 
        return -1; 
    nn=key->n/2; 
    r=key->rr[3]; /* we have to use the key schedule backwards */ 
    /* but only for the OUTERMOST recursive shell */ 
    r_turtle_encrypt(&(blk[nn]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i] ^= buf[i]; 
    r=key->rr[2]; 
    r_turtle_encrypt(&(blk[0]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i+nn] ^= buf[i]; 
    r=key->rr[1]; 
    r_turtle_encrypt(&(blk[nn]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i] ^= buf[i]; 
    r=0; 
    r_turtle_encrypt(&(blk[0]),buf,nn,key); 
    for (i=0; i<nn; i++) 
        blk[i+nn] ^= buf[i]; 
    return 0; 
}

/* 
* create turtle key from short key. 
* n must be a power of 2 and >= 4. 
*/ 
int turtle_key(TURTLEWORD *shortkey,int len, TK* key, int n) 
{
    int i, j, nn; 
    TURTLEWORD other, t; 
    HK harekey; 
    if ((n<4) || (n>TURTLEMAXN) || (key == NULL) || (shortkey == NULL)) 
        return -1; 
    nn=n*n; 
    /* first create a hare key from the shortkey */ 
    hare_key(shortkey,len,&harekey); 
    /* use hare to permute the real sboxes */ 
    for (j=0; j<nn; j++) {
        for (i=0; i<NTURTLEWORDS; i++) {
            key->sbox[j][i] = i; 
        }
        for (i=0; i<NTURTLEWORDS; i++) {
            other = hare_stream(&harekey); 
            t = key->sbox[j][i]; 
            key->sbox[j][i] = key->sbox[j][other]; 
            key->sbox[j][other] = t; 
        }
    }
    key->n=n; 
    key->rr[3] = nn/4*3; 
    key->rr[2] = nn/4*2; 
    key->rr[1] = nn/4; 
    key->rr[0] = 0; 
    return 0; 
}
/*
* Basic hare stream generator 
* (returns one TURTLEWORD) 
*/ 
TURTLEWORD hare_stream(HK* key) 
{
    TURTLEWORD r, l, t; 
    int table, otable; 
    r = key->r; 
    l = key->l; 
    table = key->table; 
    otable = 1-table; 
    r ^= key->sbox[table][0][l]; 
    l ^= key->sbox[table][1][r]; 
    r ^= key->sbox[table][2][l]; 
    l ^= key->sbox[table][3][r]; 
    t = key->sbox[otable][key->r][key->l]; 
    key->sbox[otable][key->r][key->l] = key->sbox[otable][key->r][r]; 
    key->sbox[otable][key->r][r] = t; 
    key->l = (key->l + 1) % NTURTLEWORDS; 
    if (key->l == 0) {
        key->r = (key->r + 1) % NTURTLEWORDS; 
    }
    if (key->r > 3) {
        key->r =  0; 
        key->l = 0; 
        key->table = otable; 
    }
    return l; 
}

/* 
* create hare key from short key 
*/ 
int hare_key(TURTLEWORD* shortkey,int len, HK *key) 
{
    if ((key == NULL) || (shortkey == NULL)) 
        return -1; 
    /* first create the tables from the shortkey */ 
    keyperm(key->sbox[0],shortkey,len,4);

    /* do it again for the other set */ 
    keyperm(key->sbox[1],shortkey,len,4); 
    key->table = 0; 
    key->r = 0; 
    key->l = 0; 
    return 0; 
}

/********************************************* 
* support functions ?not part of interface * 
*********************************************/ 
/* 
* recursive turtle function 
*/ 
static int r_turtle_encrypt(TURTLEWORD *in,TURTLEWORD *out,int n,TK *key) 
{
    int nn, i; 
    TURTLEWORD buf[TURTLEMAXN]; 
    if (n==2) { /* this is the basic lookup */ 
        out[1] = in[1] ^ key->sbox[r++][in[0]]; 
        out[0] = in[0] ^ key->sbox[r++][out[1]]; 
        out[1] ^= key->sbox[r++][out[0]]; 
        out[0] ^= key->sbox[r++][out[1]]; 
    } else { /* recurse */ 
        nn=n/2; 
        r_turtle_encrypt(&(in[0]),buf,nn,key); 
        for (i=0; i<nn; i++) 
            out[i+nn] = in[i+nn] ^ buf[i]; 
        r_turtle_encrypt(&(out[nn]),buf,nn,key); 
        for (i=0; i<nn; i++) 
            out[i] = in[i] ^ buf[i]; 
        r_turtle_encrypt(&(out[0]),buf,nn,key); 
        for (i=0; i<nn; i++) 
            out[i+nn] ^= buf[i]; 
        r_turtle_encrypt(&(out[nn]),buf,nn,key); 
        for (i=0; i<nn; i++) 
            out[i] ^= buf[i]; 
    }
    return 0; 
}
/* Simple key permutation expand function. 
* This is really more of an example than anything else. 
* Generate n permutations on 2“WORDBITS elements from the cryptovariable. 
* This is approximately similar to the RC? permutation generator, but 
* we go through each table WORDBITS times, which smoothes out the early 
* swaps and does a total of x log x swaps in each permutation. 
*/ 
static void keyperm(TURTLEWORD sbox[][NTURTLEWORDS],TURTLEWORD* key,int len,int n) 
{
    int a, b, i, j, k; 
    TURTLEWORD t; 
    for (b=0; b<n; b++) {
        for (i=0; i<NTURTLEWORDS; i++) {
            sbox[b][i] =i; 
        }
    }
    j=len; 
    k=0; 
    for (b=0; b<n; b++) { /* for each keygen sbox */ 
        for (a=0; a<TURTLEBITS; a++) { /* n times around for each */ 
            for (i=0; i<NTURTLEWORDS; i++) { /* swap w/ element */ 
                j = (j + key[k] + sbox[b][(a*b+i)%NTURTLEWORDS]) %NTURTLEWORDS; 
                t = sbox[b][i]; 
                sbox[b][i] = sbox[b][j]; 
                sbox[b][j] = t; 
                k=(k+1)%len; 
            }
        }
    }
}

#endif // USE_TURTLE


#ifdef USE_TIGER

typedef unsigned long word32;
word32 table[4*256][2] = {
    0xe1a833ad, 0xfc74c963 /*    0 */,    0x97f47ae2, 0xda204122 /*    1 */,
    0xbf32463c, 0x5e22924a /*    2 */,    0xd10b3e43, 0x20e43242 /*    3 */,
    0x54d7b96f, 0x97fcaab3 /*    4 */,    0xd23d4038, 0x4db37205 /*    5 */,
    0xd1976b25, 0xa8c112b0 /*    6 */,    0xba7ba2cf, 0x31ae125c /*    7 */,
    0x15527c7e, 0x8fb1d950 /*    8 */,    0x79c452ea, 0x0c94f136 /*    9 */,
    0x3039dd6b, 0x3ebdf084 /*   10 */,    0xf0396399, 0x9ea53ea3 /*   11 */,
    0x222b8ceb, 0xb4d4554a /*   12 */,    0x5ea8c2da, 0x08c1dcb3 /*   13 */,
    0xfc389bfe, 0x12f61a94 /*   14 */,    0x833371bf, 0x59f9b856 /*   15 */,
    0x8d41fa94, 0x46332e71 /*   16 */,    0x80e98e27, 0x614cf48d /*   17 */,
    0xf574a7ce, 0x429b91f2 /*   18 */,    0x639adc22, 0x51aa8f57 /*   19 */,
    0x34b3a49b, 0x25ff4405 /*   20 */,    0x1e6788b0, 0x181369a4 /*   21 */,
    0x5b1d00fb, 0xc07e56bc /*   22 */,    0x914f84e2, 0xb698a295 /*   23 */,
    0x4873abfe, 0x4208b7e6 /*   24 */,    0xea32eea7, 0x1b282b29 /*   25 */,
    0xfef3a675, 0x9aae77b4 /*   26 */,    0x0b3089ff, 0x58d30330 /*   27 */,
    0x9a8f0f9f, 0xcb5f7715 /*   28 */,    0x035982db, 0x6b994aea /*   29 */,
    0xfd26a84c, 0xc22bd508 /*   30 */,    0xd28eeb59, 0x467bc128 /*   31 */,
    0x38e9a18c, 0x91028490 /*   32 */,    0x78ce826b, 0x0958a6f8 /*   33 */,
    0x4ab7f860, 0x37f491ba /*   34 */,    0xf62a8a01, 0x9250db5c /*   35 */,
    0x24909fc6, 0xa4f2ed68 /*   36 */,    0x4b90d039, 0xf3635f54 /*   37 */,
    0xd48495c0, 0xf81b99a8 /*   38 */,    0x67127605, 0x2b8233ee /*   39 */,
    0x6c93ea6e, 0x144f948d /*   40 */,    0x5baf6a64, 0x3acc560c /*   41 */,
    0xcbbe8f8e, 0x078ffff4 /*   42 */,    0x2647bf56, 0x1111d8cd /*   43 */,
    0xf2e47242, 0xd1d998ff /*   44 */,    0xb80b52db, 0xcf71b901 /*   45 */,
    0xff25c599, 0x624f918d /*   46 */,    0x21da45f4, 0x44edd9e9 /*   47 */,
    0xd4816874, 0xdbc1e9be /*   48 */,    0x71b486a0, 0xa0635953 /*   49 */,
    0x80f959f1, 0x2b5d9062 /*   50 */,    0x89b928ef, 0xd3062861 /*   51 */,
    0x047c9af2, 0x320587ca /*   52 */,    0x78ba18b2, 0xdeb34603 /*   53 */,
    0x5e0a2a96, 0x20b8dda5 /*   54 */,    0x3ed55827, 0xa08cc327 /*   55 */,
    0x80b319dd, 0xe6867213 /*   56 */,    0xcc1cf620, 0x5a5f80ff /*   57 */,
    0x89785898, 0x73607624 /*   58 */,    0x305fd5bc, 0xca4fac4a /*   59 */,
    0x5948f5f6, 0xd764bac9 /*   60 */,    0x7cbc12dc, 0x22492738 /*   61 */,
    0xf123d2e7, 0x13645d01 /*   62 */,    0x8025af9f, 0x415fe2ba /*   63 */,
    0x702a1f6b, 0x25804fcc /*   64 */,    0x6aa99ae5, 0x378f0bcf /*   65 */,
    0xc63baa83, 0x0fb6902a /*   66 */,    0x1c38d6ce, 0x05cb7467 /*   67 */,
    0xe358852e, 0xc008201c /*   68 */,    0xa5e3503a, 0xaa133ca2 /*   69 */,
    0xd880cf6c, 0x49651091 /*   70 */,    0x05a94a4a, 0x26754470 /*   71 */,
    0xa4d4584d, 0xa8cd5fb9 /*   72 */,    0x3c7a72ed, 0x69e3bbd2 /*   73 */,
    0x472331a2, 0xef50fe64 /*   74 */,    0x4b660b13, 0x837c71d7 /*   75 */,
    0xb1ac68a9, 0xedefdba3 /*   76 */,    0x216ee2dd, 0x7511865f /*   77 */,
    0x0322ff35, 0xc3991875 /*   78 */,    0xde701939, 0x4ed0fa7b /*   79 */,
    0x1cc2c653, 0x7f5ea4ea /*   80 */,    0x539e9e29, 0xde9bbe3a /*   81 */,
    0x0c6efb14, 0xf32f9fe2 /*   82 */,    0xbec874ac, 0x4671c17c /*   83 */,
    0xc3258069, 0x4e0bca7e /*   84 */,    0xd11ca8b3, 0x85632351 /*   85 */,
    0x62075441, 0x7102549d /*   86 */,    0xdc7c2c6d, 0x9b6fd4ca /*   87 */,
    0xc7e487bd, 0x7b143d5f /*   88 */,    0xbde70eaa, 0x8887e5c5 /*   89 */,
    0x05ed0abb, 0x4b317594 /*   90 */,    0x567d217a, 0x4dba4554 /*   91 */,
    0x19f1db5d, 0xf46afd7d /*   92 */,    0xd60fa2dd, 0xd8f9f487 /*   93 */,
    0x05200c82, 0x63bed4f9 /*   94 */,    0x2dbc73d4, 0x3b42034c /*   95 */,
    0xb75a8d4a, 0xba1d0af8 /*   96 */,    0x4b84a26e, 0x76a76095 /*   97 */,
    0x41a05ca6, 0xe8888f9a /*   98 */,    0x4157128b, 0x87271d81 /*   99 */,
    0xa3017b95, 0xdd1e63c0 /*  100 */,    0x0e46e03c, 0x60b319f0 /*  101 */,
    0xeb8df917, 0xa9af9799 /*  102 */,    0xb2401e8f, 0x10596503 /*  103 */,
    0xfb05c62c, 0x4d5b1ae5 /*  104 */,    0x2e558a66, 0xa71b10a8 /*  105 */,
    0xc2a7e3c5, 0xb812edd5 /*  106 */,    0x618557d0, 0x06e81ae1 /*  107 */,
    0x81555e01, 0xfaf51e57 /*  108 */,    0x8bb072de, 0x3cc163be /*  109 */,
    0x062e19d0, 0x13d39f6d /*  110 */,    0x7c07ed7f, 0x39b41b0d /*  111 */,
    0x63f33432, 0x04dc6f16 /*  112 */,    0x3469a6a2, 0x1dc31300 /*  113 */,
    0x97e2ad38, 0xcce18e53 /*  114 */,    0xd4e7c06a, 0xb9dd6a86 /*  115 */,
    0x93ed76c1, 0x6b100d22 /*  116 */,    0x4b7f38c4, 0x3b1200af /*  117 */,
    0x65f48eed, 0xc15bdb85 /*  118 */,    0x8913f0a2, 0x9553f55c /*  119 */,
    0x1f25f59c, 0x0f92f88b /*  120 */,    0x9fc20723, 0xb7af4a9c /*  121 */,
    0x9062bcdf, 0x24036415 /*  122 */,    0x8b8c7d37, 0xbf16ee6f /*  123 */,
    0xe8bac1b4, 0x00703031 /*  124 */,    0x3f6232ee, 0x8f98d1d5 /*  125 */,
    0x081d362d, 0xc4085be1 /*  126 */,    0xcb534719, 0x362624de /*  127 */,
    0x0f9bfb2a, 0x5eabc524 /*  128 */,    0x3d5fbbe7, 0xa4dfc56b /*  129 */,
    0xdd250ec9, 0xb05a8e0b /*  130 */,    0x67766e48, 0xfa93b69b /*  131 */,
    0x72ca61fc, 0xe913a674 /*  132 */,    0x7898704d, 0x1762f64e /*  133 */,
    0xef7a23b2, 0xfaf81e81 /*  134 */,    0x50d6d2c4, 0x0b4d8695 /*  135 */,
    0x3345240c, 0xd1e9d511 /*  136 */,    0x0f3f93ef, 0xd643758f /*  137 */,
    0x5e2c95f8, 0x80e4ec45 /*  138 */,    0x9694a39e, 0x7844b3fc /*  139 */,
    0x401e4468, 0x16fb510b /*  140 */,    0xe413f2ef, 0xe270400c /*  141 */,
    0x0a1b437b, 0x742d1655 /*  142 */,    0x29aeb1b4, 0x23a83caf /*  143 */,
    0xab34a221, 0x986a2a42 /*  144 */,    0x2644bf2c, 0x4ceb68d6 /*  145 */,
    0x13675f5b, 0xa4b28dc3 /*  146 */,    0xf9051c27, 0x3b49f390 /*  147 */,
    0x52a66c28, 0x781640d6 /*  148 */,    0xa4c2c8c5, 0xf2b2edfe /*  149 */,
    0x69f0b888, 0x2295527d /*  150 */,    0x27aac4e7, 0x803716ee /*  151 */,
    0x5666637b, 0xa42fb3b8 /*  152 */,    0x709d1fac, 0xf5d7af62 /*  153 */,
    0x1ce66e02, 0xfcc56385 /*  154 */,    0xa1abc9f4, 0x32828789 /*  155 */,
    0xa872b71c, 0x1d8673e6 /*  156 */,    0xa9c5c2e0, 0x4548be23 /*  157 */,
    0x1c1a60c9, 0x1442d2d9 /*  158 */,    0x78f91b5e, 0x201a4561 /*  159 */,
    0x46dc6919, 0xe3298061 /*  160 */,    0x1f39c360, 0xe3071a31 /*  161 */,
    0x589ab0ed, 0x891b8d7b /*  162 */,    0x9c85ba06, 0x6cff4fa5 /*  163 */,
    0x32835753, 0x0629ea39 /*  164 */,    0xd1fb004e, 0xdd02d4ad /*  165 */,
    0xf2775d5d, 0x5a32957a /*  166 */,    0xfd7da60a, 0x0531a727 /*  167 */,
    0x7a8692eb, 0x7666904e /*  168 */,    0xf10aab69, 0x046bda55 /*  169 */,
    0xd991371b, 0x69b6ebb5 /*  170 */,    0xbcb2ef5b, 0xebb05c06 /*  171 */,
    0x00c73acf, 0x230194b0 /*  172 */,    0x5e7682e0, 0x99102d5a /*  173 */,
    0x1d187d16, 0xc4769d5e /*  174 */,    0xc73585f9, 0x2e8c5d32 /*  175 */,
    0xe2641001, 0x3df8e57f /*  176 */,    0x072fc7a5, 0x7a13cdad /*  177 */,
    0x9edc017e, 0x7d848c33 /*  178 */,    0x2f1468e4, 0xaeb59cab /*  179 */,
    0x125f428f, 0x942c838b /*  180 */,    0x0e2558c7, 0xa862ca4c /*  181 */,
    0x7cfde223, 0x72efd966 /*  182 */,    0xd440982c, 0x8a2b3770 /*  183 */,
    0x9e97d15a, 0x38bd7ee4 /*  184 */,    0x62772725, 0x240e0438 /*  185 */,
    0x975b1025, 0xc59762f5 /*  186 */,    0xc6ca15b2, 0xa4ee2093 /*  187 */,
    0x772bad73, 0x398bb69a /*  188 */,    0x021752e1, 0xfce89b71 /*  189 */,
    0x1f169a64, 0x759b59c2 /*  190 */,    0x1680ef94, 0x1b0e66f3 /*  191 */,
    0x9e0dd7f8, 0x87b74b9d /*  192 */,    0xf014cbea, 0x112e7f18 /*  193 */,
    0xd41e6200, 0x61ed8cfb /*  194 */,    0xb2a306c3, 0xef6be8b0 /*  195 */,
    0x013b4dbb, 0x122f2ded /*  196 */,    0x4b5e904f, 0x84b2b1fb /*  197 */,
    0xf67477f9, 0xab8c1c62 /*  198 */,    0xab147a4f, 0xf015c8c9 /*  199 */,
    0xc2b700ca, 0x0af45b8a /*  200 */,    0xd2e5b3e2, 0x43923f2b /*  201 */,
    0x6516e93f, 0x3178ea25 /*  202 */,    0xd1c13b28, 0x6d2bf510 /*  203 */,
    0xdf802036, 0x4f16d764 /*  204 */,    0xb7c912e2, 0x5fc00aa9 /*  205 */,
    0x1105a7c2, 0x15b01446 /*  206 */,    0x64dc494e, 0x187f7ec4 /*  207 */,
    0x3aa58ee0, 0xc175a0ab /*  208 */,    0xf9fadf2e, 0xb94a2273 /*  209 */,
    0x2a51b391, 0x45468ba3 /*  210 */,    0x4533b4b1, 0x201035c5 /*  211 */,
    0xe11838e6, 0xa132c63f /*  212 */,    0x7787d8c8, 0x6f02a79a /*  213 */,
    0x70ea1cce, 0xd329506e /*  214 */,    0x72e76c72, 0x751e5803 /*  215 */,
    0xe6d74f3a, 0xdd3b3910 /*  216 */,    0x43523faf, 0x6226690e /*  217 */,
    0x23d0c248, 0xae686165 /*  218 */,    0xfcd9618f, 0x1759c9ad /*  219 */,
    0x37e493ea, 0x4691f94e /*  220 */,    0x6c7ae2e2, 0xa29878d0 /*  221 */,
    0x1303c41f, 0xc5e5d0ba /*  222 */,    0xb327b3e9, 0x16e17785 /*  223 */,
    0xd54e35d8, 0x1c4406c9 /*  224 */,    0xe2efd363, 0x4056d4ee /*  225 */,
    0x60930423, 0x3abf8b6c /*  226 */,    0xd7c25290, 0x51d681ca /*  227 */,
    0xc1f43312, 0x3f356091 /*  228 */,    0xa4a12041, 0x3a628e49 /*  229 */,
    0xf960a194, 0xfbd6935a /*  230 */,    0x48ab4e94, 0xfa08e95c /*  231 */,
    0x09f87ea9, 0x9f8216b6 /*  232 */,    0xb4c0cb7b, 0x71ca94f1 /*  233 */,
    0xe09a9b52, 0x1a49e9a6 /*  234 */,    0x07e087e5, 0xd0879e2a /*  235 */,
    0x9f48169e, 0x5c1c1a28 /*  236 */,    0x212ba2e3, 0x0660e7f7 /*  237 */,
    0x2401d16d, 0x750a9b3e /*  238 */,    0x12721d84, 0x13638f56 /*  239 */,
    0x71e6fccf, 0x66036bd7 /*  240 */,    0xdad4e7b8, 0xe7628749 /*  241 */,
    0xa5d665b5, 0x2e188a14 /*  242 */,    0x6a42f07f, 0x938cdedf /*  243 */,
    0xa1d02e4e, 0xbd3709e3 /*  244 */,    0xd1da68c9, 0x15b274e8 /*  245 */,
    0x83e7466a, 0x2372c756 /*  246 */,    0x1f7e30b7, 0x6ff27995 /*  247 */,
    0x2d18bd19, 0x61c9f44c /*  248 */,    0x352d4738, 0x915ecee5 /*  249 */,
    0xae45746c, 0x762a60d6 /*  250 */,    0x11f7bd4c, 0x99c562b8 /*  251 */,
    0xf6ad8941, 0x62a73cf2 /*  252 */,    0xd5dd72e4, 0x6948552e /*  253 */,
    0x2600feba, 0x162f47a2 /*  254 */,    0x61ce872e, 0x00d59827 /*  255 */,
    0x1d8ea3b7, 0xa0c2c1f5 /*  256 */,    0xc3caebfc, 0x8e8e39b4 /*  257 */,
    0xeb08b656, 0x12718adc /*  258 */,    0x0dd1ae5d, 0xd4322ad4 /*  259 */,
    0x80bd2979, 0x4b4aa345 /*  260 */,    0x0e04b042, 0xf1016b97 /*  261 */,
    0x0d6ddb3f, 0x5c1f0a42 /*  262 */,    0xe64112da, 0xe5fc0aee /*  263 */,
    0x4128ec99, 0x3300d1e2 /*  264 */,    0xa59ac3f5, 0xb0e2f9c8 /*  265 */,
    0x6c0f4d75, 0xe20be816 /*  266 */,    0x2c0fd3a3, 0x42f33745 /*  267 */,
    0x6ef1fcf5, 0x68225ddc /*  268 */,    0x8a7e32e4, 0xcc1fc445 /*  269 */,
    0x280e0b08, 0xc6540226 /*  270 */,    0xbf09e1c9, 0x0d47a0e9 /*  271 */,
    0xc9176aae, 0xfb812614 /*  272 */,    0xbcbfff31, 0x169aec1f /*  273 */,
    0x214a17e8, 0xf6ea8984 /*  274 */,    0x90604c3c, 0x05f877e9 /*  275 */,
    0x708914a5, 0xda4d4ca8 /*  276 */,    0x4b3df8ca, 0xcc615147 /*  277 */,
    0x87e37005, 0x74cc4e4e /*  278 */,    0xcd15f4fc, 0x6ae69a27 /*  279 */,
    0x75491b08, 0xf656bf79 /*  280 */,    0x16085fb1, 0xcf8623bb /*  281 */,
    0x3aca268f, 0x5ffc6f46 /*  282 */,    0x37160909, 0x0c210bc2 /*  283 */,
    0xc6557fa9, 0x7fad6fa7 /*  284 */,    0x3f20f2e5, 0x10e7327c /*  285 */,
    0x2a0d1856, 0x7679ceab /*  286 */,    0x0e545b63, 0x0bc9b9ba /*  287 */,
    0x64bf1196, 0x45507c22 /*  288 */,    0xb594f375, 0xbda69e8a /*  289 */,
    0x778d687a, 0xeb42894c /*  290 */,    0x22f0fa1b, 0x46aec3ee /*  291 */,
    0x50661fd0, 0x5840d6fa /*  292 */,    0x77664043, 0xa7b148e6 /*  293 */,
    0x005a05db, 0xac69813b /*  294 */,    0x93e8e61f, 0xdfd02b70 /*  295 */,
    0x98695a78, 0xc89d8c1f /*  296 */,    0x8775db7e, 0xee1a4e9e /*  297 */,
    0xf784ff98, 0xbbdde786 /*  298 */,    0x521d2f60, 0xc56fc05f /*  299 */,
    0x2ebae25c, 0x85388081 /*  300 */,    0xe4d1c2e5, 0x73cfa193 /*  301 */,
    0x2bfb35a3, 0x169e891f /*  302 */,    0x5da0b50e, 0xf83bc17b /*  303 */,
    0x0057d88e, 0x8f1fd140 /*  304 */,    0xad8a07ba, 0x54c241f6 /*  305 */,
    0xbccfc90b, 0xdfab8904 /*  306 */,    0xb58f98f9, 0x885410f4 /*  307 */,
    0x30420a1c, 0xe6537f5c /*  308 */,    0xa48088cc, 0x82013e95 /*  309 */,
    0x8ad0aab0, 0xd506c537 /*  310 */,    0x6aabc831, 0x54dabcc9 /*  311 */,
    0xbc8a89e8, 0x9ad46ab5 /*  312 */,    0xf8e3673a, 0x0eae7881 /*  313 */,
    0xb54ec8a2, 0x27be6eb6 /*  314 */,    0x6c2545c7, 0x8e9d94dc /*  315 */,
    0x861e6600, 0x8bb2a25b /*  316 */,    0xa88282e6, 0xd6971fca /*  317 */,
    0x2df943f1, 0xc7c24593 /*  318 */,    0xbcfb2fa9, 0xf5adda4c /*  319 */,
    0xacf08f75, 0xd9de375e /*  320 */,    0x967f0bff, 0xfbdef351 /*  321 */,
    0xf2011a9d, 0xb31488bc /*  322 */,    0x481f46d8, 0xb91a6c09 /*  323 */,
    0x1f2ef548, 0x745619ae /*  324 */,    0xd1b9d044, 0x5e612534 /*  325 */,
    0x14573f86, 0x0db30833 /*  326 */,    0x317fba54, 0xdac44c03 /*  327 */,
    0xd0aac857, 0x5c2b474b /*  328 */,    0x7850e3f7, 0x1d41a364 /*  329 */,
    0x7309a1bc, 0x93afe6f6 /*  330 */,    0x773c7b2d, 0x38cb6969 /*  331 */,
    0xed73d9b4, 0x913dc335 /*  332 */,    0x5d3452e7, 0x296f8ef2 /*  333 */,
    0x3ff8604f, 0x77e70007 /*  334 */,    0x0a478943, 0xf22fe20d /*  335 */,
    0x4898466d, 0x24ad9c7c /*  336 */,    0x8f650f33, 0x83e9a6cc /*  337 */,
    0x38447b2f, 0xa77d8874 /*  338 */,    0xeb9ee4b7, 0xfacfb90e /*  339 */,
    0xff0bf073, 0xf359b200 /*  340 */,    0x0ee218cd, 0x39b11be3 /*  341 */,
    0x9eddc45b, 0x25504c2f /*  342 */,    0x08429c77, 0x5fbddd5c /*  343 */,
    0xf4caf7c7, 0x2f6225e1 /*  344 */,    0xe9bd7fb4, 0x3cd5dd57 /*  345 */,
    0x31b37ac5, 0xf08f6d27 /*  346 */,    0x82449184, 0xf1083de6 /*  347 */,
    0x45d75c67, 0xa8b8e51f /*  348 */,    0x02e512f7, 0x8d47fc19 /*  349 */,
    0x31f67d9c, 0x270ccc8b /*  350 */,    0x5992e3ee, 0xe090fbde /*  351 */,
    0xf321fd55, 0x7e6bf28a /*  352 */,    0x785a1378, 0x2af55827 /*  353 */,
    0x7e76ccb0, 0x9cd6872d /*  354 */,    0x7d2d9295, 0x3b750513 /*  355 */,
    0xefd7ebaf, 0x816c5c52 /*  356 */,    0x4a1c5056, 0x14010282 /*  357 */,
    0x18536921, 0x5dfd8f2b /*  358 */,    0xef168e99, 0xc4b76d95 /*  359 */,
    0x27db3636, 0xf1a90277 /*  360 */,    0x5a2bfb70, 0x5b69083b /*  361 */,
    0x0e7d53df, 0x6c60e567 /*  362 */,    0x9d5bc7eb, 0xba360274 /*  363 */,
    0xbd2bcf1b, 0xbe4306e9 /*  364 */,    0xb787e2f8, 0xe01f5b40 /*  365 */,
    0x32f59aea, 0xc72187ff /*  366 */,    0xa8dd5d89, 0xed0203af /*  367 */,
    0x9fc9a45c, 0xb82a57a8 /*  368 */,    0x704f17bd, 0xc1110b92 /*  369 */,
    0xc3b91d42, 0x704f87e5 /*  370 */,    0x00bd3074, 0x6d3b5218 /*  371 */,
    0xcfb4e6db, 0x1f6ff5b4 /*  372 */,    0x7745a8de, 0xff61f831 /*  373 */,
    0x91dafef7, 0x86aac317 /*  374 */,    0xb5e960bc, 0x49a1eeee /*  375 */,
    0x4bfb65a6, 0xc3f0e01d /*  376 */,    0xcb98873d, 0x7bfd322e /*  377 */,
    0xcc382cf9, 0xd8516ca7 /*  378 */,    0xb752ed41, 0x6364d601 /*  379 */,
    0x158042ce, 0xb4ce28c3 /*  380 */,    0x6b38a2f9, 0x33e7c967 /*  381 */,
    0x34f3a738, 0x78564373 /*  382 */,    0xf729b723, 0xea841c60 /*  383 */,
    0x3b616b44, 0x02f9bdc6 /*  384 */,    0x69252bf1, 0x582dbdfd /*  385 */,
    0x09fb7ed3, 0x64a8869d /*  386 */,    0x934cde52, 0xaee1ae2d /*  387 */,
    0xae90d106, 0xad619f06 /*  388 */,    0xa47fe057, 0xcbb1efd1 /*  389 */,
    0x1b4093cc, 0xae460613 /*  390 */,    0x8cbc52df, 0xcf9b7e27 /*  391 */,
    0x6f1ca416, 0x8537cda4 /*  392 */,    0x3c0503fa, 0x8a916d11 /*  393 */,
    0x8af20502, 0x3432d4d7 /*  394 */,    0xc26a13a8, 0x2da2ab8e /*  395 */,
    0x7ce4b572, 0xcb49499e /*  396 */,    0x20e972f9, 0x96ce389e /*  397 */,
    0x36e1c485, 0x287b0ef7 /*  398 */,    0x557421ce, 0xd7f62432 /*  399 */,
    0xd70a123b, 0x5db812d5 /*  400 */,    0x521a2f36, 0xf0396068 /*  401 */,
    0x4f3dcf65, 0x58017655 /*  402 */,    0x26db8c31, 0xef97fb22 /*  403 */,
    0x8e7cdc32, 0x2c743869 /*  404 */,    0xd19838d0, 0xa600d580 /*  405 */,
    0xa5c62892, 0xd6e34a00 /*  406 */,    0x537034f1, 0x34950f70 /*  407 */,
    0x833cd385, 0x587eab4a /*  408 */,    0xbc738fb6, 0xa92597f4 /*  409 */,
    0x48bdde1c, 0xa1135b17 /*  410 */,    0xdd71390e, 0xe6d07f1b /*  411 */,
    0xd4492826, 0xd1d46b78 /*  412 */,    0xd59b32fa, 0xfa96a6b5 /*  413 */,
    0x48e0d1d3, 0xc890ca6c /*  414 */,    0xa4cf8b69, 0xd5683df3 /*  415 */,
    0x73a2d923, 0x977778f3 /*  416 */,    0x4b00337b, 0x975513c4 /*  417 */,
    0x857020f7, 0x4d79751d /*  418 */,    0xc86b2a10, 0x205d4738 /*  419 */,
    0x6e59c76e, 0xba77d2cb /*  420 */,    0x0dc17058, 0x8160cc3f /*  421 */,
    0x2f4dcd68, 0x0e908d0c /*  422 */,    0x2a431614, 0xb98f9fc9 /*  423 */,
    0xa65c02f5, 0x2ac489e0 /*  424 */,    0x2dd01b73, 0xc9b9c2e7 /*  425 */,
    0x0577b726, 0x1d04d347 /*  426 */,    0xe8896f65, 0x9f0e4498 /*  427 */,
    0x3cadabe9, 0xd75f8c42 /*  428 */,    0x8a4cf2fa, 0x5d6e15ec /*  429 */,
    0x49eeee30, 0x78c585e0 /*  430 */,    0xf31bf513, 0xd2ea45c4 /*  431 */,
    0x2e4a801b, 0xe146dd01 /*  432 */,    0x33f537bf, 0x2e61c53f /*  433 */,
    0xcaa27188, 0x21d275c5 /*  434 */,    0x5bead80e, 0x5203944d /*  435 */,
    0x5e35c299, 0x487a7b1d /*  436 */,    0x4afbc8d1, 0x5cb0b2de /*  437 */,
    0xa8c3523d, 0x273dc108 /*  438 */,    0x00170847, 0x3e792002 /*  439 */,
    0xda6d4165, 0xec0b6676 /*  440 */,    0x9e4e973f, 0xd85dfcca /*  441 */,
    0xd321803f, 0x89e55a87 /*  442 */,    0xf29085dc, 0x584c1825 /*  443 */,
    0xa4f11e9d, 0xeddaae2c /*  444 */,    0x3eedc2fb, 0xa0468303 /*  445 */,
    0x4bec0b8e, 0x29e94154 /*  446 */,    0x42565fbe, 0xdf5c5e85 /*  447 */,
    0xcad34702, 0x3b05332f /*  448 */,    0x2cea4bf4, 0xc57d68aa /*  449 */,
    0x10e5d21a, 0x153b748d /*  450 */,    0xee7a76ed, 0x93b9d042 /*  451 */,
    0x3d01bdc5, 0xc68d157f /*  452 */,    0x77240059, 0x3800a98d /*  453 */,
    0x224af703, 0x5fda04f4 /*  454 */,    0xd7eaea69, 0xa473b05c /*  455 */,
    0xfe8d70d4, 0xbe42441c /*  456 */,    0x0fbb230c, 0xf7e127bd /*  457 */,
    0x91ec5949, 0xe5c6d2b7 /*  458 */,    0x1da7ab32, 0x127aeda2 /*  459 */,
    0x0b569141, 0xf464cf06 /*  460 */,    0xe39f82fc, 0x031ef23b /*  461 */,
    0x4deb18dc, 0xc90e0cd8 /*  462 */,    0x90a2c958, 0xccce6656 /*  463 */,
    0x667bfefa, 0x76c4983d /*  464 */,    0x25c04f48, 0x6d981a05 /*  465 */,
    0x562723ac, 0x0a947436 /*  466 */,    0x710924cc, 0xd47f2d57 /*  467 */,
    0x1deea8f0, 0x5580bec1 /*  468 */,    0xa45e58d2, 0x13609f2c /*  469 */,
    0xacc08cd9, 0x878748f0 /*  470 */,    0xaebddc8c, 0x296d4195 /*  471 */,
    0x12adbf44, 0x818921a2 /*  472 */,    0x7f28afc9, 0x16745190 /*  473 */,
    0x5fa63252, 0x52b759f8 /*  474 */,    0x28afd199, 0xdba7b13f /*  475 */,
    0x63ba04f4, 0xfaefe1d0 /*  476 */,    0xa84052fc, 0x67e66062 /*  477 */,
    0x4fd93529, 0x7933c84c /*  478 */,    0xfffd23f3, 0xca4f7f27 /*  479 */,
    0x0214b5e2, 0xc092fe5b /*  480 */,    0x1eb5438d, 0x04a4cd70 /*  481 */,
    0x9c69844d, 0xee0d73fe /*  482 */,    0x0398c2aa, 0x0524795c /*  483 */,
    0xfdcaa32c, 0xe3835823 /*  484 */,    0xd087905b, 0xeeb086db /*  485 */,
    0x363611ae, 0xaf248bec /*  486 */,    0x7571beae, 0xae56d1ee /*  487 */,
    0x35ceeec3, 0x43d00f48 /*  488 */,    0xe0963b85, 0x26188c84 /*  489 */,
    0x1d600b6c, 0xce97d138 /*  490 */,    0x33b6f7f0, 0x84e586cd /*  491 */,
    0xcb1e87a8, 0x006a02ba /*  492 */,    0x5df212fd, 0xbacedf89 /*  493 */,
    0x50d84277, 0x295883c0 /*  494 */,    0x4e488d9e, 0xc7b187e8 /*  495 */,
    0xadbc6cd9, 0x1a515379 /*  496 */,    0x06aa57c2, 0x9bb07fdb /*  497 */,
    0xd1acd5df, 0xd26673a6 /*  498 */,    0xa6287089, 0x47dac661 /*  499 */,
    0xdda79e58, 0x6196f175 /*  500 */,    0x0da0d8d3, 0xc9007c7a /*  501 */,
    0xbfbdb674, 0xd8c1cfe8 /*  502 */,    0x4b44a0c1, 0x14406227 /*  503 */,
    0x59ee2d33, 0x1517ecde /*  504 */,    0x6103b742, 0x45acb677 /*  505 */,
    0xda2be476, 0x2a785868 /*  506 */,    0x4ecd2d56, 0x4d135a4a /*  507 */,
    0x2373fa5c, 0x16f52484 /*  508 */,    0x01a3e2fe, 0x1d964db0 /*  509 */,
    0x52d66fc5, 0xda7d4f44 /*  510 */,    0x9d94f738, 0xb42380ba /*  511 */,
    0x495413c1, 0x5410b988 /*  512 */,    0xff905b06, 0x32dc2246 /*  513 */,
    0x17ee2661, 0xc6cf726e /*  514 */,    0x39a71e68, 0x88801266 /*  515 */,
    0xcc839983, 0xff989bd8 /*  516 */,    0x4ada205c, 0xa560532a /*  517 */,
    0x39334b49, 0x007d02d4 /*  518 */,    0x221782e4, 0x994af270 /*  519 */,
    0x8d0f5ca3, 0xe85eca75 /*  520 */,    0xd261430f, 0x6430e15a /*  521 */,
    0x98d5bd8f, 0x9669d0a8 /*  522 */,    0x58d543bd, 0x07412fd7 /*  523 */,
    0x9ad77d0f, 0x1d70456f /*  524 */,    0xb654a2fe, 0x706ebcd7 /*  525 */,
    0x54d47c12, 0x7aa20ab9 /*  526 */,    0xebef51d3, 0xb195987b /*  527 */,
    0xf5eddab9, 0xafef1ea6 /*  528 */,    0xe8856f4b, 0xdae8d4a1 /*  529 */,
    0x6d1087f2, 0xab387226 /*  530 */,    0xcc37bc46, 0xb9466f7b /*  531 */,
    0xac5f84bf, 0x8e9b343a /*  532 */,    0x770368d5, 0x80bf49d9 /*  533 */,
    0xb3bae01f, 0x381a46d1 /*  534 */,    0xf9eb7406, 0x1e3483c9 /*  535 */,
    0xa11f9b12, 0xbaa5a71b /*  536 */,    0x42decfcb, 0x73d41b4d /*  537 */,
    0x66909699, 0x034a57d8 /*  538 */,    0x73ec7913, 0xb07ff354 /*  539 */,
    0xf22ce0b3, 0x23fb6739 /*  540 */,    0x6bf672ff, 0xc4452a0e /*  541 */,
    0x56d39960, 0x2ac7b63d /*  542 */,    0x3a2bcb7e, 0xbf17a14c /*  543 */,
    0x918581a0, 0xf9ae74b4 /*  544 */,    0xe17b6380, 0x61f4871d /*  545 */,
    0xa353d884, 0x9f9171de /*  546 */,    0x5ec66a25, 0xfafcbc81 /*  547 */,
    0x8c3c8ffb, 0x1c9ede8c /*  548 */,    0xa33cb05d, 0x5b0f3078 /*  549 */,
    0x3d3075f5, 0x50b77add /*  550 */,    0xc0be5629, 0x932e1302 /*  551 */,
    0xc43fca82, 0x7ceb85a1 /*  552 */,    0xb34b4b88, 0x93684620 /*  553 */,
    0x245a6fa3, 0x6f2bdf18 /*  554 */,    0x8ee49f7a, 0x79bdc8e1 /*  555 */,
    0x5a805366, 0x39868813 /*  556 */,    0x20a732f0, 0x271d9925 /*  557 */,
    0x57d1a6bd, 0xdbec71a1 /*  558 */,    0x99762518, 0xac89b90d /*  559 */,
    0x3c2e4898, 0x436dd9d2 /*  560 */,    0xd95077c4, 0x08103988 /*  561 */,
    0xe8953915, 0x83f97196 /*  562 */,    0xe1550803, 0x3ca20886 /*  563 */,
    0x6c187a26, 0x9aa177ee /*  564 */,    0xd066f8d6, 0x375f2627 /*  565 */,
    0xc6a61aca, 0x8954bdc9 /*  566 */,    0x9682384c, 0x0928a45c /*  567 */,
    0xe850f9f2, 0x4e226247 /*  568 */,    0x24b9d745, 0xb2fc7013 /*  569 */,
    0xe11448bc, 0xdb1c5648 /*  570 */,    0x99fbc5d1, 0x32eb9c6e /*  571 */,
    0xb2e4d61a, 0x4f01aafd /*  572 */,    0xd559f200, 0x8ae5075d /*  573 */,
    0x69c0b30b, 0x7b113d25 /*  574 */,    0xe8c19fb3, 0xa9fbc2de /*  575 */,
    0xd8c6ff8f, 0x8d3c2fe0 /*  576 */,    0xc2457b09, 0xaf2cece3 /*  577 */,
    0x2ed88aa7, 0x6762704e /*  578 */,    0x84e5b6e2, 0x7d68559b /*  579 */,
    0x4cf57552, 0x28a40130 /*  580 */,    0x0d8f406f, 0x12bf1dc6 /*  581 */,
    0x402daf90, 0xb101f1c5 /*  582 */,    0x6d452a6e, 0x8e123495 /*  583 */,
    0x0c703861, 0x117930dd /*  584 */,    0xa5265301, 0xd1909bf6 /*  585 */,
    0xafdf11c6, 0x47fdde89 /*  586 */,    0xa302eb37, 0xec1951fb /*  587 */,
    0x194949ce, 0x468bbbc7 /*  588 */,    0x890ac201, 0xddbd7684 /*  589 */,
    0x6bced059, 0x2b35f899 /*  590 */,    0x371df95e, 0xa67ddaaf /*  591 */,
    0x746eb687, 0xd8fb840e /*  592 */,    0xbb3b8f4d, 0x37389e5e /*  593 */,
    0x641aeb39, 0x5ccb7007 /*  594 */,    0x177454c1, 0xae1ea190 /*  595 */,
    0x3bd1608d, 0xb7a7aa92 /*  596 */,    0x4ab988e7, 0xed0f0375 /*  597 */,
    0xcaa34466, 0xd9ae34b1 /*  598 */,    0x44180c81, 0x030cc5ee /*  599 */,
    0x309167d1, 0xd3b01d73 /*  600 */,    0x1583efce, 0xe023c5ea /*  601 */,
    0x6d99eaef, 0xb4de55c9 /*  602 */,    0xbe1a019e, 0xa5572579 /*  603 */,
    0x81adcc71, 0x5c16dda1 /*  604 */,    0x3ebb8201, 0x3195e4ab /*  605 */,
    0x6dcceda6, 0xdb5ab41d /*  606 */,    0x856863f8, 0xa4efe360 /*  607 */,
    0x20076d7f, 0x22baea2c /*  608 */,    0xa4208382, 0xde5341b9 /*  609 */,
    0xba4c3cca, 0x40247fbf /*  610 */,    0xa9f302af, 0xe0c4fea5 /*  611 */,
    0x1bbd5bb9, 0x35ba44e4 /*  612 */,    0x76e2d060, 0xc85ffa14 /*  613 */,
    0x4429d93b, 0x014b78bd /*  614 */,    0x1becfea3, 0x78055527 /*  615 */,
    0x53b1a641, 0xa5f7fb09 /*  616 */,    0x86f16b8a, 0x00b7f0dd /*  617 */,
    0x3b44c3f9, 0x10ceddf9 /*  618 */,    0xd92137f5, 0x6e84fa06 /*  619 */,
    0xe9f13f25, 0x6291fe7b /*  620 */,    0xe35d5202, 0x946d53d2 /*  621 */,
    0x6fcb0af4, 0x7c8f7f91 /*  622 */,    0xd4a3cd93, 0x9150fb31 /*  623 */,
    0xcb9f2466, 0x6c884f3a /*  624 */,    0xac1687c7, 0x756ff324 /*  625 */,
    0xff8f9d5c, 0x349d7f77 /*  626 */,    0x3c83a08e, 0x21894aaa /*  627 */,
    0xfb8a56e5, 0xc3bded46 /*  628 */,    0xa31b18e8, 0xa4bfe0c4 /*  629 */,
    0xcda06e01, 0x3af8bba9 /*  630 */,    0xe1bfd0c6, 0xfeffe670 /*  631 */,
    0x77c1d5b0, 0x774ed8a0 /*  632 */,    0xf76ef747, 0x2f5b2ab0 /*  633 */,
    0xf80e9c03, 0x8caf5439 /*  634 */,    0xe4385d5b, 0x17b2ce93 /*  635 */,
    0x4156b2d9, 0x681c1056 /*  636 */,    0xa80e1203, 0xf735c1f9 /*  637 */,
    0x60c91742, 0x2ca43b05 /*  638 */,    0x33ff273d, 0x9ed204f3 /*  639 */,
    0x6737db5e, 0xb647a559 /*  640 */,    0x950b9b0b, 0x0d7ba68f /*  641 */,
    0x35c1eeee, 0x18f67e3f /*  642 */,    0xcf125e6d, 0x523f97bf /*  643 */,
    0xdb664110, 0x52b087a9 /*  644 */,    0xd0455061, 0x7f0fd773 /*  645 */,
    0x472603d6, 0x5295ffa6 /*  646 */,    0xb883c2e9, 0x73e976c9 /*  647 */,
    0x9be21420, 0x3a85b646 /*  648 */,    0x68dc7304, 0x3eef55a3 /*  649 */,
    0xb6c8751c, 0xf880dc69 /*  650 */,    0xfe3083b2, 0xd1f09310 /*  651 */,
    0xa8ba259c, 0x7fa73120 /*  652 */,    0x5cbfe203, 0x4a1d3020 /*  653 */,
    0x72b734af, 0xdcc9f68a /*  654 */,    0x824a91d8, 0x9b441cc4 /*  655 */,
    0x03d08246, 0x01060a67 /*  656 */,    0x8ee09f40, 0xa49758fb /*  657 */,
    0x7b043f7f, 0x0d5f7ee7 /*  658 */,    0x62a2fc5b, 0x93e5e3b5 /*  659 */,
    0xba424c4c, 0xd0c220fb /*  660 */,    0x0d7ea8ea, 0x5a5fcd12 /*  661 */,
    0xd19d98ac, 0x8a3132a2 /*  662 */,    0x8f56a41b, 0xe8e3f702 /*  663 */,
    0xbf02439f, 0x0ccc93dc /*  664 */,    0xe8490fc0, 0x5d738f86 /*  665 */,
    0x74834e26, 0x556153a9 /*  666 */,    0x0947a929, 0x9a2e67ad /*  667 */,
    0x001fa840, 0x8522530a /*  668 */,    0x0161a204, 0xaee49e47 /*  669 */,
    0x74b641fd, 0x7cfeb2fe /*  670 */,    0xd096fb83, 0x89b62585 /*  671 */,
    0xaf78493d, 0x4bc56085 /*  672 */,    0x77d6a385, 0x4ba30b66 /*  673 */,
    0xb1469001, 0xf1c87daf /*  674 */,    0xf4319a3a, 0xd5ab30ca /*  675 */,
    0x9a2f3778, 0x6ec5ca5d /*  676 */,    0x4998e062, 0x35beb4c1 /*  677 */,
    0x5b133d72, 0xb2ee769e /*  678 */,    0x6619963e, 0x6ddd875b /*  679 */,
    0xe322820f, 0xde137172 /*  680 */,    0x59b68b8d, 0x7d17ba79 /*  681 */,
    0x324d2730, 0xc152dbd9 /*  682 */,    0x145fdf8f, 0x535c3c2a /*  683 */,
    0x78731bf3, 0x8bad75e4 /*  684 */,    0xb6127205, 0x01bc0d7e /*  685 */,
    0x76b46e4b, 0x2d137d72 /*  686 */,    0x2fe1652d, 0x86383d56 /*  687 */,
    0x5a11f025, 0x9594c593 /*  688 */,    0x60cba7d9, 0xe2bfbdc1 /*  689 */,
    0x0688e192, 0xd5206d57 /*  690 */,    0x87b04818, 0x06518cdf /*  691 */,
    0x8a0b32a3, 0xfcc863af /*  692 */,    0x76c138eb, 0x010eaa60 /*  693 */,
    0xd499c247, 0xeb8bb99a /*  694 */,    0x3ced7851, 0xe3c71895 /*  695 */,
    0x0643b17f, 0x90595e08 /*  696 */,    0xca14075a, 0x8cabe45c /*  697 */,
    0x0ff7f049, 0x3d334219 /*  698 */,    0x3f66f5e6, 0x0c9a00b7 /*  699 */,
    0xd0d78ea7, 0x913896be /*  700 */,    0x6bc43205, 0x54947ca6 /*  701 */,
    0x77b37b98, 0xdd3839e6 /*  702 */,    0x7e3ccfc8, 0x83aa4627 /*  703 */,
    0xf6b9b71d, 0xef532bb1 /*  704 */,    0x68b0bb1e, 0x7adb603c /*  705 */,
    0x4cbb4234, 0xc9896c10 /*  706 */,    0x1a40e6f7, 0x4707d9d4 /*  707 */,
    0x6ad82ddf, 0x7bdb0d01 /*  708 */,    0xa3fa7064, 0xec5e911f /*  709 */,
    0x5e10671d, 0x0328fd86 /*  710 */,    0x03b05a73, 0x68c1a8ee /*  711 */,
    0x2a53f0fe, 0x63903cae /*  712 */,    0x3b819316, 0xab3f1f4f /*  713 */,
    0xcdb2d953, 0x9a14ca5a /*  714 */,    0x497d2b4c, 0xc6c8d534 /*  715 */,
    0x372c015b, 0xa8b3b898 /*  716 */,    0x2f65f206, 0xb76ceacd /*  717 */,
    0x79b188e6, 0x8d6df46a /*  718 */,    0xdd783963, 0x711c5ee8 /*  719 */,
    0x92416e04, 0x3a1280df /*  720 */,    0x51a6bf53, 0x11e71297 /*  721 */,
    0x82fd93c6, 0xbef26cc8 /*  722 */,    0xaddf94d6, 0x88cd25e9 /*  723 */,
    0x49b4280b, 0x09dea653 /*  724 */,    0xd024c8ec, 0xc7be87be /*  725 */,
    0xd896fce3, 0x3bd53082 /*  726 */,    0xda834c96, 0xddbb3927 /*  727 */,
    0x4e742f6e, 0x35e71934 /*  728 */,    0xabfe1fd3, 0xcad34933 /*  729 */,
    0x8b7ca26d, 0x0605418a /*  730 */,    0x547541a3, 0x8ff6a9c2 /*  731 */,
    0x9f80740e, 0xbe3dd962 /*  732 */,    0xd416c207, 0x1b3459f4 /*  733 */,
    0x8bbfa533, 0x2d81b0ee /*  734 */,    0x2bc3930d, 0x7e9e67b9 /*  735 */,
    0x3eea25fc, 0x74e1e6ed /*  736 */,    0x4a8bc397, 0xb8f2b502 /*  737 */,
    0xc83ff457, 0x925b6b80 /*  738 */,    0x406e32b4, 0xba7362ee /*  739 */,
    0x29901336, 0x97d140b5 /*  740 */,    0x0c5d0065, 0xa20e7e6d /*  741 */,
    0x620d91b8, 0x6372747e /*  742 */,    0xa1572eb9, 0x52a5c970 /*  743 */,
    0x62945ede, 0x072ef7da /*  744 */,    0x2c6cab9f, 0xda667416 /*  745 */,
    0x49377b76, 0x72e6c9ca /*  746 */,    0x6f8c670a, 0x38347e5f /*  747 */,
    0xf7e5f7b2, 0xb4b8fb4c /*  748 */,    0x89c88207, 0x6e1cc71b /*  749 */,
    0x8daeb281, 0xdea67b52 /*  750 */,    0x7a1f0da8, 0x7b0f7f7b /*  751 */,
    0xd982dce3, 0xcea04b0c /*  752 */,    0x3371c7dc, 0x4f1e676d /*  753 */,
    0x0e7245e9, 0x86b46b48 /*  754 */,    0xd2fee093, 0xfb28bef3 /*  755 */,
    0x097d0e62, 0x25e4e918 /*  756 */,    0x497658ed, 0x7e5e641d /*  757 */,
    0xeb83268e, 0x8c1fb77a /*  758 */,    0x871a10db, 0xd8ae5ac9 /*  759 */,
    0x95b49d4d, 0xc965d471 /*  760 */,    0x9dd9275c, 0xf9faae09 /*  761 */,
    0x06f15480, 0xdec640fa /*  762 */,    0x7a949d60, 0xf16142dc /*  763 */,
    0x6f496a66, 0xca431c17 /*  764 */,    0x3e795208, 0xc1e43642 /*  765 */,
    0x8eacdfdf, 0x8ecb37d7 /*  766 */,    0xc96a6742, 0x6871884c /*  767 */,
    0x852b93db, 0x196ea11a /*  768 */,    0x2b66cb10, 0xe72a1ad8 /*  769 */,
    0x53b4a67b, 0x7a2d6af0 /*  770 */,    0x658d8e72, 0x3cee0bf8 /*  771 */,
    0xf95909ad, 0xa4e7836a /*  772 */,    0x76a09066, 0x59be5bbc /*  773 */,
    0x6509bb64, 0xb4ccfb77 /*  774 */,    0x5eeef2fe, 0x4d98ea02 /*  775 */,
    0xb9d5ccbd, 0x9cbcb207 /*  776 */,    0x0e37b319, 0x188ed9ec /*  777 */,
    0xd4bb2d99, 0x4bb7c83a /*  778 */,    0x94abb3c7, 0xbb9f1769 /*  779 */,
    0xc6aded19, 0xd1ce3ef1 /*  780 */,    0xe22a1208, 0x25bca469 /*  781 */,
    0x80aaec2c, 0x2ef0f24b /*  782 */,    0x18b5c1ed, 0x66f3900d /*  783 */,
    0x21c34ac3, 0x533d0638 /*  784 */,    0x245bdf55, 0x8e36cc44 /*  785 */,
    0x99e7f70c, 0x6f866ab8 /*  786 */,    0xf80d3c50, 0x7d94570e /*  787 */,
    0xd835f4d9, 0x32e92ccc /*  788 */,    0xa3d9d8ef, 0x340e416b /*  789 */,
    0xef805039, 0xec683e63 /*  790 */,    0x25b1e410, 0xc2827b5b /*  791 */,
    0xddf50b2d, 0x6ef39fad /*  792 */,    0x7ea43fd5, 0x372203df /*  793 */,
    0x926606a3, 0xb7984f6a /*  794 */,    0xafb2e92e, 0x64ddebe6 /*  795 */,
    0x2ef250cd, 0xd7495fdb /*  796 */,    0x97dce209, 0x88941390 /*  797 */,
    0x82a9097a, 0xde15becf /*  798 */,    0x76f13b88, 0x6365a9de /*  799 */,
    0xcd5bf1ba, 0xadfc6c46 /*  800 */,    0x1d41d39a, 0x15427faf /*  801 */,
    0xdf29589e, 0x43ef6960 /*  802 */,    0x8b9cda3f, 0xaf4aa413 /*  803 */,
    0xb802ff05, 0xc0fcc61e /*  804 */,    0xd0032077, 0x0f5d280a /*  805 */,
    0x6906e50f, 0x0505726f /*  806 */,    0xfc84c633, 0x478c0b94 /*  807 */,
    0xf1053a9c, 0x203a7d33 /*  808 */,    0xef11cb92, 0x47b63eb2 /*  809 */,
    0x5020dfbd, 0x2379c7aa /*  810 */,    0xbaca0f84, 0x2d0bb073 /*  811 */,
    0x8656d371, 0xedd471a5 /*  812 */,    0x5c7da21a, 0xdb6b81c8 /*  813 */,
    0x94a716c8, 0x8f3a7933 /*  814 */,    0xc54c9522, 0x60d7a2af /*  815 */,
    0x68f4b8a2, 0xf7bbc164 /*  816 */,    0x0636e7de, 0xbc6e211a /*  817 */,
    0x156baa20, 0x37586928 /*  818 */,    0x2d2b781e, 0xe000f018 /*  819 */,
    0x98eeea30, 0x4eff6f70 /*  820 */,    0x0c3c68f0, 0xebbd1eb9 /*  821 */,
    0xf28c8ad4, 0x3db2b55b /*  822 */,    0xc258b856, 0xbd769cee /*  823 */,
    0x14267a0c, 0xf2805ad9 /*  824 */,    0x608f475f, 0x664a68a5 /*  825 */,
    0x1debb8d6, 0x8f6a4fea /*  826 */,    0xc5c135eb, 0xe63984f0 /*  827 */,
    0xeeba4624, 0xf35f928f /*  828 */,    0x012f721a, 0x3e33f0ef /*  829 */,
    0x95963315, 0x2f6f25b7 /*  830 */,    0x14970fcd, 0x5d59ba60 /*  831 */,
    0x049c6faa, 0x328a2782 /*  832 */,    0xfe1beb13, 0x547ad475 /*  833 */,
    0x5aaefbb1, 0x2bb068d1 /*  834 */,    0xb0bb26fc, 0x21b64d2d /*  835 */,
    0x78cbe56c, 0xddf209c2 /*  836 */,    0x3965b079, 0xc60d0558 /*  837 */,
    0x7cf31faa, 0x655fe957 /*  838 */,    0xa92b9a78, 0x32602c27 /*  839 */,
    0x3846a97b, 0xc5c7386f /*  840 */,    0xd1fcc31b, 0x85ee9399 /*  841 */,
    0xdba581e0, 0xfc4bc61b /*  842 */,    0xdfd85b41, 0xa077598e /*  843 */,
    0x561fb9d8, 0xfadab459 /*  844 */,    0xb5d0321b, 0x921b6e16 /*  845 */,
    0x97944063, 0xdf84e03b /*  846 */,    0x63e36968, 0x5bcbc331 /*  847 */,
    0xb0342691, 0x8c498c90 /*  848 */,    0xe701ff58, 0xfb8686e0 /*  849 */,
    0x90e05c43, 0x00196899 /*  850 */,    0x434ac4db, 0x526c9922 /*  851 */,
    0x67a7d098, 0x6b05a224 /*  852 */,    0x768ff8f1, 0x915dfb07 /*  853 */,
    0xf679b470, 0x8dfc2c43 /*  854 */,    0x70ef7c9b, 0xb76abd70 /*  855 */,
    0x6c67e8eb, 0x870e1505 /*  856 */,    0x416a5fd8, 0x9472cd7c /*  857 */,
    0xa96f6afa, 0x682c4e5b /*  858 */,    0xfae081a8, 0x59a52d1b /*  859 */,
    0xbd733c8b, 0x0064d533 /*  860 */,    0x6a81f21c, 0xe5e3dd3d /*  861 */,
    0x99925db1, 0x8fa8acaf /*  862 */,    0xb13ed302, 0x583ddbf2 /*  863 */,
    0x5cdddd89, 0xd608e2be /*  864 */,    0xe0f6f39c, 0x82a2394b /*  865 */,
    0xe622add4, 0xf4726751 /*  866 */,    0xd6ca72b9, 0x9422e637 /*  867 */,
    0x4783dbc3, 0xe9083c86 /*  868 */,    0xa3b8407a, 0x7cbde2b7 /*  869 */,
    0x70f04945, 0xb6a9604f /*  870 */,    0x47b26ebe, 0x2c544dc9 /*  871 */,
    0x8087175b, 0x5945e39c /*  872 */,    0xb2c7db95, 0xb405f86f /*  873 */,
    0x671a3303, 0xc41dc58b /*  874 */,    0x05f7a70f, 0x12d3e298 /*  875 */,
    0x15d8af4f, 0x16efe70e /*  876 */,    0x1f33c21c, 0x48bb4b64 /*  877 */,
    0x9b917a1e, 0x20dd6723 /*  878 */,    0x008a3dad, 0x45bfe4c4 /*  879 */,
    0xf7759470, 0x10d737cd /*  880 */,    0xd9ec07d1, 0x29bdebb6 /*  881 */,
    0x2c550e66, 0xe8eb6709 /*  882 */,    0x685910a8, 0xd5d8323c /*  883 */,
    0x2750c6ff, 0x770bd5d9 /*  884 */,    0xdfe188f3, 0x580dd856 /*  885 */,
    0xfa76ee1b, 0xee46a33b /*  886 */,    0x1e8540e0, 0xa24dde02 /*  887 */,
    0xa39746ca, 0x2b9cc032 /*  888 */,    0x23346751, 0xd3a91242 /*  889 */,
    0x24d40c1d, 0x30fd4dcb /*  890 */,    0x100fcd75, 0xdc10b625 /*  891 */,
    0x7d2c22f3, 0x1d6a08e8 /*  892 */,    0xd4d4821d, 0xab93ba8b /*  893 */,
    0xac9f876c, 0xd0f22398 /*  894 */,    0x6fc5a758, 0x4220fc85 /*  895 */,
    0x930e4b68, 0x6b959deb /*  896 */,    0xc1d10b15, 0xc1c99e21 /*  897 */,
    0x61975ff8, 0xcc4466c1 /*  898 */,    0xfbe8ce87, 0x068d8f42 /*  899 */,
    0x073cb12b, 0x061e7f3b /*  900 */,    0x0c1bd07b, 0x335dcf05 /*  901 */,
    0x83fc73e1, 0x16e3e738 /*  902 */,    0xe4593203, 0x27476e5b /*  903 */,
    0xc7b8853a, 0xfed3aed8 /*  904 */,    0xa4a2e31e, 0xe23d4d35 /*  905 */,
    0xe29ee527, 0xaddec4fb /*  906 */,    0x2a16f3dc, 0x854e8ba2 /*  907 */,
    0xd58095a6, 0x23f52ac2 /*  908 */,    0x8886521d, 0xff6b28b2 /*  909 */,
    0xae9ea4b9, 0x8017ee1c /*  910 */,    0xbe1001f2, 0x40920556 /*  911 */,
    0x3fa60250, 0xb554f2f9 /*  912 */,    0xbab60f6a, 0x58e5408d /*  913 */,
    0xa7dab089, 0xb1ad6679 /*  914 */,    0x9e786c65, 0x4733db57 /*  915 */,
    0xe619bc56, 0x9411188d /*  916 */,    0x394418f4, 0x0ebdb5a4 /*  917 */,
    0x0d6308b6, 0x3e902a34 /*  918 */,    0xbb2c1425, 0xac31ff94 /*  919 */,
    0xebd8b4aa, 0xb01a8b6e /*  920 */,    0x151f7fea, 0x02c17718 /*  921 */,
    0xa059be30, 0x09cf4c3b /*  922 */,    0x351d1933, 0x4e7c5f3f /*  923 */,
    0x4ce5185a, 0x39704b9c /*  924 */,    0x3d37121e, 0x523397e9 /*  925 */,
    0xa08cb107, 0x304caa80 /*  926 */,    0x0c6c6b9d, 0x3d041d27 /*  927 */,
    0xeb4eb947, 0x0f235817 /*  928 */,    0xa3ac13af, 0xfff1f3f8 /*  929 */,
    0xed1c011b, 0xa5166531 /*  930 */,    0x21071a44, 0x89f9285c /*  931 */,
    0xd6f5a782, 0x1213b2ef /*  932 */,    0x766e507c, 0xe90dac53 /*  933 */,
    0x87e9ad8c, 0x673c6e20 /*  934 */,    0x92ef0648, 0x112b8fee /*  935 */,
    0x1ff9f329, 0x82616904 /*  936 */,    0x858cfba7, 0x2165a20b /*  937 */,
    0x7e13974a, 0x75a0c37b /*  938 */,    0x40254f99, 0x07aa24bc /*  939 */,
    0xa4498b0e, 0x4ffb6d76 /*  940 */,    0xe2e8e21f, 0xb51a0501 /*  941 */,
    0xa28ade55, 0xd1616504 /*  942 */,    0x5bb7d537, 0x3a8626e8 /*  943 */,
    0x87e7603f, 0x49e2be35 /*  944 */,    0xac9117e3, 0x960da553 /*  945 */,
    0x335e62bd, 0x897f65e9 /*  946 */,    0xb396b823, 0xcaaf7461 /*  947 */,
    0xb6d1a2bd, 0xa0265b31 /*  948 */,    0xa297a8f5, 0xc55c92f2 /*  949 */,
    0x01603252, 0x9fd9a12c /*  950 */,    0x69b3e86b, 0x97150027 /*  951 */,
    0x32192299, 0x54a8469a /*  952 */,    0xf6fa8764, 0x40f9ddfe /*  953 */,
    0x3bde6053, 0xe1814bac /*  954 */,    0x6b3c65f0, 0xb1e8f849 /*  955 */,
    0x0cae0eb1, 0x46868e40 /*  956 */,    0x979aa21f, 0x08e26438 /*  957 */,
    0xa389eba2, 0x81862188 /*  958 */,    0xaa023fd2, 0x37f83eb9 /*  959 */,
    0x228f2727, 0x94a11343 /*  960 */,    0x94872b28, 0x2e2958ce /*  961 */,
    0x7881b34e, 0x7ed764a2 /*  962 */,    0x46165601, 0xfb55c166 /*  963 */,
    0x96be9de9, 0x3f29f593 /*  964 */,    0xdfc0e07e, 0x90ac89a1 /*  965 */,
    0x8ae6d727, 0xb776e518 /*  966 */,    0x3f86da8d, 0x1c1f9070 /*  967 */,
    0x56396108, 0x17ee2430 /*  968 */,    0x67570320, 0x5f8d07d2 /*  969 */,
    0xf988496d, 0x4e72c2ec /*  970 */,    0x76449b57, 0x7a16cdd7 /*  971 */,
    0x64027165, 0x5c01a02a /*  972 */,    0x5b4b7210, 0x6cbad25f /*  973 */,
    0xa58708f0, 0x31bbecfc /*  974 */,    0x095ea97d, 0x256a477a /*  975 */,
    0xce17de1e, 0xee707961 /*  976 */,    0x8d7c2f6d, 0xc5350a29 /*  977 */,
    0xbec304d0, 0x6240546a /*  978 */,    0xd9a504e0, 0x3c1b1d7b /*  979 */,
    0x758a9815, 0xbd2c9ef5 /*  980 */,    0x0cfa38f6, 0x7b0c7f50 /*  981 */,
    0x146c6cfd, 0xef232814 /*  982 */,    0x065abca0, 0x810921c9 /*  983 */,
    0x7a4a9078, 0xe93501c6 /*  984 */,    0xe8c58fed, 0x7f2132c5 /*  985 */,
    0xb7421277, 0xba533a1c /*  986 */,    0x805bb1bd, 0x33449154 /*  987 */,
    0xcb56e419, 0x628cc1f4 /*  988 */,    0x00ec3211, 0xcf824186 /*  989 */,
    0xb785154e, 0xd1d0a870 /*  990 */,    0x57990317, 0x22ec5f4c /*  991 */,
    0x6ab09506, 0x283fde70 /*  992 */,    0x766133a1, 0x6c41bd94 /*  993 */,
    0xf4066561, 0x56a95312 /*  994 */,    0x7c35a2ce, 0x7ec16a70 /*  995 */,
    0x55668350, 0x4b2f3848 /*  996 */,    0x3923707f, 0x565c66f0 /*  997 */,
    0x9ee301d2, 0x18c06c00 /*  998 */,    0xdd2d9ec3, 0x07f3b102 /*  999 */,
    0x9e6adfe8, 0xbb7cef6d /* 1000 */,    0x58321baa, 0x9eb56ca8 /* 1001 */,
    0x750dfb80, 0x2634b15c /* 1002 */,    0x9b52e714, 0xec8266e1 /* 1003 */,
    0x23bb67cc, 0x6816e3df /* 1004 */,    0xb59e0211, 0x226abfad /* 1005 */,
    0xb984229b, 0x82f463e4 /* 1006 */,    0xa6e57db2, 0x2f5e680d /* 1007 */,
    0x16584cfe, 0x72fe349e /* 1008 */,    0x6f4737e6, 0xf36c6f0f /* 1009 */,
    0x3a48b6f3, 0x3a0253da /* 1010 */,    0x0ec450ad, 0xaf77b685 /* 1011 */,
    0x45438e8c, 0xd932d1aa /* 1012 */,    0x755dc8f8, 0x22ac5caf /* 1013 */,
    0x185996a8, 0x306daf0d /* 1014 */,    0xb4f080e5, 0x8cfd425b /* 1015 */,
    0xc18a0e57, 0x7eb3cc03 /* 1016 */,    0xc9af9766, 0xad48979b /* 1017 */,
    0x43c7c49a, 0x9225398c /* 1018 */,    0xa66a0d7a, 0xa6b03a6e /* 1019 */,
    0x9b1fda70, 0x7f9104b9 /* 1020 */,    0x6a4fc212, 0x75322ed4 /* 1021 */,
    0xba724fe9, 0x32292f69 /* 1022 */,    0xf530d75d, 0x2ccf70de /* 1023 */
};

/* NOTE that this code is NOT FULLY OPTIMIZED for any  */
/* machine. Assembly code might be much faster on some */
/* machines, especially if the code is compiled with   */
/* gcc.                                                */

/* The number of passes of the hash function.          */
/* Three passes are recommended.                       */
/* Use four passes when you need extra security.       */
/* Must be at least three.                             */
#define PASSES 3

extern word32 table[4*256][2];

#define t1 (table)
#define t2 (table+256)
#define t3 (table+256*2)
#define t4 (table+256*3)

#define sub64(s0, s1, p0, p1) \
      temps0 = (p0); \
      tcarry = s0 < temps0; \
      s0 -= temps0; \
      s1 -= (p1) + tcarry;

#define add64(s0, s1, p0, p1) \
      temps0 = (p0); \
      s0 += temps0; \
      tcarry = s0 < temps0; \
      s1 += (p1) + tcarry;

#define xor64(s0, s1, p0, p1) \
      s0 ^= (p0); \
      s1 ^= (p1);

#define mul5(s0, s1) \
      tempt0 = s0<<2; \
      tempt1 = (s1<<2)|(s0>>30); \
      add64(s0, s1, tempt0, tempt1);

#define mul7(s0, s1) \
      tempt0 = s0<<3; \
      tempt1 = (s1<<3)|(s0>>29); \
      sub64(tempt0, tempt1, s0, s1); \
      s0 = tempt0; \
      s1 = tempt1;

#define mul9(s0, s1) \
      tempt0 = s0<<3; \
      tempt1 = (s1<<3)|(s0>>29); \
      add64(s0, s1, tempt0, tempt1);

#define save_abc \
      aa0 = a0; \
      aa1 = a1; \
      bb0 = b0; \
      bb1 = b1; \
      cc0 = c0; \
      cc1 = c1;

#define round_tiger(a0,a1,b0,b1,c0,c1,x0,x1,mul) \
      xor64(c0, c1, x0, x1); \
      temp0  = t1[((c0)>>(0*8))&0xFF][0] ; \
      temp1  = t1[((c0)>>(0*8))&0xFF][1] ; \
      temp0 ^= t2[((c0)>>(2*8))&0xFF][0] ; \
      temp1 ^= t2[((c0)>>(2*8))&0xFF][1] ; \
      temp0 ^= t3[((c1)>>(0*8))&0xFF][0] ; \
      temp1 ^= t3[((c1)>>(0*8))&0xFF][1] ; \
      temp0 ^= t4[((c1)>>(2*8))&0xFF][0] ; \
      temp1 ^= t4[((c1)>>(2*8))&0xFF][1] ; \
      sub64(a0, a1, temp0, temp1); \
      temp0  = t4[((c0)>>(1*8))&0xFF][0] ; \
      temp1  = t4[((c0)>>(1*8))&0xFF][1] ; \
      temp0 ^= t3[((c0)>>(3*8))&0xFF][0] ; \
      temp1 ^= t3[((c0)>>(3*8))&0xFF][1] ; \
      temp0 ^= t2[((c1)>>(1*8))&0xFF][0] ; \
      temp1 ^= t2[((c1)>>(1*8))&0xFF][1] ; \
      temp0 ^= t1[((c1)>>(3*8))&0xFF][0] ; \
      temp1 ^= t1[((c1)>>(3*8))&0xFF][1] ; \
      add64(b0, b1, temp0, temp1); \
      if((mul)==5) \
	{mul5(b0, b1);} \
      else \
	if((mul)==7) \
	  {mul7(b0, b1);} \
	else \
	  {mul9(b0, b1)};

#define pass(a0,a1,b0,b1,c0,c1,mul) \
      round_tiger(a0,a1,b0,b1,c0,c1,x00,x01,mul); \
      round_tiger(b0,b1,c0,c1,a0,a1,x10,x11,mul); \
      round_tiger(c0,c1,a0,a1,b0,b1,x20,x21,mul); \
      round_tiger(a0,a1,b0,b1,c0,c1,x30,x31,mul); \
      round_tiger(b0,b1,c0,c1,a0,a1,x40,x41,mul); \
      round_tiger(c0,c1,a0,a1,b0,b1,x50,x51,mul); \
      round_tiger(a0,a1,b0,b1,c0,c1,x60,x61,mul); \
      round_tiger(b0,b1,c0,c1,a0,a1,x70,x71,mul);

#define key_schedule \
      sub64(x00, x01, x70^0xA5A5A5A5, x71^0xA5A5A5A5); \
      xor64(x10, x11, x00, x01); \
      add64(x20, x21, x10, x11); \
      sub64(x30, x31, x20^((~x10)<<19), ~x21^(((x11)<<19)|((x10)>>13))); \
      xor64(x40, x41, x30, x31); \
      add64(x50, x51, x40, x41); \
      sub64(x60, x61, ~x50^(((x40)>>23)|((x41)<<9)), x51^((~x41)>>23)); \
      xor64(x70, x71, x60, x61); \
      add64(x00, x01, x70, x71); \
      sub64(x10, x11, x00^((~x70)<<19), ~x01^(((x71)<<19)|((x70)>>13))); \
      xor64(x20, x21, x10, x11); \
      add64(x30, x31, x20, x21); \
      sub64(x40, x41, ~x30^(((x20)>>23)|((x21)<<9)), x31^((~x21)>>23)); \
      xor64(x50, x51, x40, x41); \
      add64(x60, x61, x50, x51); \
      sub64(x70, x71, x60^0x89ABCDEF, x61^0x01234567);

#define feedforward \
      xor64(a0, a1, aa0, aa1); \
      sub64(b0, b1, bb0, bb1); \
      add64(c0, c1, cc0, cc1);

#ifdef UNROLL_COMPRESS
#define compress \
      save_abc \
      pass(a0,a1,b0,b1,c0,c1,5); \
      key_schedule; \
      pass(c0,c1,a0,a1,b0,b1,7); \
      key_schedule; \
      pass(b0,b1,c0,c1,a0,a1,9); \
      for(pass_no=3; pass_no<PASSES; pass_no++) { \
        key_schedule \
	pass(a0,a1,b0,b1,c0,c1,9); \
	tmpa=a0; a0=c0; c0=b0; b0=tmpa; \
	tmpa=a1; a1=c1; c1=b1; b1=tmpa;} \
      feedforward
#else
#define compress \
      save_abc \
      for(pass_no=0; pass_no<PASSES; pass_no++) { \
        if(pass_no != 0) {key_schedule} \
	pass(a0,a1,b0,b1,c0,c1,(pass_no==0?5:pass_no==1?7:9)) \
	tmpa=a0; a0=c0; c0=b0; b0=tmpa; \
	tmpa=a1; a1=c1; c1=b1; b1=tmpa;} \
      feedforward
#endif

#define tiger_compress_macro(str, state) \
{ \
  register word32 a0, a1, b0, b1, c0, c1, tmpa; \
  word32 aa0, aa1, bb0, bb1, cc0, cc1; \
  word32 x00, x01, x10, x11, x20, x21, x30, x31, \
         x40, x41, x50, x51, x60, x61, x70, x71; \
  register word32 temp0, temp1, tempt0, tempt1, temps0, tcarry; \
  word32 i; \
  int pass_no; \
\
  a0 = state[0]; \
  a1 = state[1]; \
  b0 = state[2]; \
  b1 = state[3]; \
  c0 = state[4]; \
  c1 = state[5]; \
\
  x00=str[0*2]; x01=str[0*2+1]; x10=str[1*2]; x11=str[1*2+1]; \
  x20=str[2*2]; x21=str[2*2+1]; x30=str[3*2]; x31=str[3*2+1]; \
  x40=str[4*2]; x41=str[4*2+1]; x50=str[5*2]; x51=str[5*2+1]; \
  x60=str[6*2]; x61=str[6*2+1]; x70=str[7*2]; x71=str[7*2+1]; \
\
  compress; \
\
  state[0] = a0; \
  state[1] = a1; \
  state[2] = b0; \
  state[3] = b1; \
  state[4] = c0; \
  state[5] = c1; \
}

#ifdef UNROLL_COMPRESS
/* The compress function is inlined */
#define tiger_compress(str, state) \
  tiger_compress_macro(((word32*)str), ((word32*)state))
#else
/* The compress function is a function */
void tiger_compress(word32 *str, word32 state[6])
{
  tiger_compress_macro(((word32*)str), ((word32*)state));
}
#endif

void tiger(word32 *str, word32 length, word32 res[6])
{
  register word32 i, j;
  byte temp[64];

  res[0]=0x89ABCDEF;
  res[1]=0x01234567;
  res[2]=0x76543210;
  res[3]=0xFEDCBA98;
  res[4]=0xC3B2E187;
  res[5]=0xF096A5B4;

  for(i=length; i>=64; i-=64)
    {
      tiger_compress(str, res);
      str += 16;
    }

  for(j=0; j<i; j++)
    temp[j] = ((byte*)str)[j];

  temp[j++] = 0x01;
  for(; j&7; j++)
    temp[j] = 0;
  
  if(j>56)
    {
      for(; j<64; j++)
	    temp[j] = 0;
      tiger_compress(((word32*)temp), res);
      j=0;
    }

  for(; j<56; j++)
    temp[j] = 0;
  ((word32*)(&(temp[56])))[0] = ((word32)length)<<3;
  ((word32*)(&(temp[56])))[1] = 0;
  tiger_compress(((word32*)temp), res);
}

#endif // USE_TIGER
//=============================================================================================================================
#ifdef USE_SEAL2
#pragma warning(disable: 4244)
#define ALG_OK 0
#define ALG_NOTOK 1
#define ROT2(x) (((x) >>2) | ((x) << 30))
#define ROT8(x) (((x) >>8) | ((x) << 24))
#define ROT9(x) (((x) >>9) | ((x) << 23))
#define ROT16(x) (((x) >> 16) | ((x) << 16))
#define ROT24(x) (((x) >> 24) | ((x) << 8))
#define ROT27(x) (((x) >> 27) | ((x) << 5))

#define WORD(cp) ((cp[0]<<24)|(cp[1]<<16)|(cp[2]<<8)|(cp[3]))

#define F1_SEAL2(x, y, z) (((x) & (y)) | ((~(x)) & (z)))
#define F2_SEAL2(x, y, z) ((x) ^ (y) ^ (z)) 
#define F3_SEAL2(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define F4_SEAL2(x, y, z) ((x) ^ (y) ^ (z))

static int g(unsigned char* in,int i,unsigned long *h)
{

    unsigned long h0,h1,h2,h3,h4,a,b,c,d,e,temp;
    unsigned char *kp;
    unsigned long w[80];

    kp = in;
    h0 = WORD(kp); kp += 4;
    h1 = WORD(kp); kp += 4;
    h2 = WORD(kp); kp += 4;
    h3 = WORD(kp); kp += 4;
    h4 = WORD(kp); kp += 4;

    w[0] = i;
    for (i=1;i<16;i++) w[i] = 0;

    for (i=16;i<80;i++) w[i] = w[i-3]^w[i-8]^w[i-14]^w[i-16];

    a = h0; b = h1; c = h2; d = h3; e = h4;

    for(i=0;i<20;i++) {
        temp = ROT27(a) + F1_SEAL2(b, c, d) + e + w[i] + 0x5a827998;
        e = d; d = c; c = ROT2(b); b = a; a = temp;
    }

    for (i=20;i<40;i++) {
        temp = ROT27(a) + F2_SEAL2(b, c, d) + e + w[i] + 0x6ef9eba1;
        e = d; d = c; c = ROT2(b); b = a; a = temp;
    }
    for (i=40;i<60;i++) {
        temp = ROT27(a) + F3_SEAL2(b, c, d) + e + w[i] + 0x7f1cbcdc;
        e = d; d = c; c = ROT2(b); b = a; a = temp;
    }
    for (i=60;i<80;i++) {
        temp = ROT27(a) + F4_SEAL2(b, c, d) + e + w[i] + 0xaa62d1d6;
        e = d; d = c; c = ROT2(b); b = a; a = temp;
    } 

    h[0] = h0+a; h[1] = h1+b; h[2] = h2+c; h[3] = h3+d; h[4] = h4+e;

    return (ALG_OK);
}         

unsigned long gamma (unsigned char *a ,int i)
{
    unsigned long h[5];

    (void) g(a, i/5, h);
    return h[i % 5];
}

int seal_init( seal_ctx *result, unsigned char *key )
{         
    int i;
    unsigned long h[5];

    for (i=0;i<510;i+=5)
        g(key, i/5, &(result->t[i]));
    /* horrible special case for the end */
    g(key, 510/5, h);
    for(i=510;i<512;i++)
        result->t[i] = h[i-510];
    /* 0x1000 mod 5 is +1, so have horrible special case for the start */
    g(key, (-1+0x1000)/5, h);
    for (i=0;i<4;i++)
        result->s[i] = h[i+1];
    for (i=4;i<254;i+=5)
        g(key, (i+0x1000)/5, &(result->s[i]));
    /* horrible special case for the end */
    g(key, (254+0x1000)/5, h);
    for (i=254;i<256;i++)
        result->s[i] = h[i-254];
    /* 0x2000 mod 5 is +2, so have horrible special case at the start */
    g(key, (-2+0x2000)/5, h);
    for(i=0;i<3;i++)
        result->r[i] = h[i+2];
    for (i=3;i<13;i+=5)
        g(key,(i+0x2000)/5,&(result->r[i]));
    /* horrible special case for the end */
    g(key, (13+0x2000)/5, h);
    for (i=13;i<16;i++)
        result->r[i] = h[i-13];
    return (ALG_OK);
}

int seal(seal_ctx *key, unsigned long in, unsigned long *out)
{
    int i,j,l;         
    unsigned long a,b,c,d,n1,n2,n3,n4,*wp;
    unsigned short p,q;

    wp = out;
    for (l=0;l<4;l++) {
        a = in ^ key->r[4*l];
        b = ROT8(in) ^ key->r[4*l+1];
        c = ROT16(in) ^ key->r[4*l+2];
        d = ROT24(in) ^ key->r[4*l+3];
    }

    for (j=0;j<2;j++) {
        p= a & 0x7fc;
        b += key->t[p/4];
        a = ROT9(a);

        p = b & 0x7fc;
        c += key->t[p/4];
        b = ROT9(b);

        p = c & 0x7fc;
        d += key->t[p/4];
        c = ROT9(c);

        p = d & 0x7fc;
        a += key->t[p/4];
        d = ROT9(d);

        n1 = d; n2=b; n3=a; n4=c;

        p = a & 0x7fc;
        b += key->t[p/4];
        a = ROT9(a);

        p = b & 0x7fc;
        c += key->t[p/4];
        b = ROT9(b);

        p = c & 0x7fc;
        d += key->t[p/4];
        c = ROT9(c);

        p = d & 0x7fc;
        a += key->t[p/4];
        d = ROT9(d);

        /* This generates 64 32-bit words, or 256 bytes of keystream. */
        for (i=0;i<64;i++) {

            p = a & 0x7fc;
            b += key->t[p/4];
            a = ROT9(a);
            b ^= a;

            q = b & 0x7fc;
            c ^= key->t[q/4];
            b = ROT9(b);
            c += b;

            p = (p+c) & 0x7fc;
            d += key->t[p/4];
            c = ROT9(c);
            d ^= c;

            q = (q+d) & 0x7fc;
            a ^= key->t[q/4];
            d = ROT9(d);
            a += d;

            p = (p+a) & 0x7fc;
            b ^= key->t[p/4];
            a = ROT9(a);

            q = (q+b) & 0x7fc;
            c += key->t[q/4];
            b = ROT9(b);

            p = (p+c) & 0x7fc;
            d ^= key->t[p/4];
            c = ROT9(c);

            q = (q+d) & 0x7fc;
            a += key->t[q/4];
            d = ROT9(d);

            *wp = b + key->s[4*i]; wp++;
            *wp = c ^ key->s[4*i+1]; wp++;
            *wp = d + key->s[4*i+2]; wp++;
            *wp = a ^ key->s[4*i+3]; wp++;

            if(i&1) {
                a += n3;
                c += n4;
            } else {
                a += n1;
                c += n2;
            }
        }
    }	
    return (ALG_OK);
}


/* Added call to refill ks_buf and reset counter and ks_pos. */
void seal_refill_buffer(seal_ctx *c){
    seal(c,c->counter,c->ks_buf);
    c->counter++;
    c->ks_pos = 0;
}

void seal_key(seal_ctx *c, unsigned char *key){
    seal_init(c,key);
    c->counter = 0; /* By default, init to zero. */
    c->ks_pos = WORDS_PER_SEAL_CALL;
    /* Refill keystream buffer on next call. */
}

/* This encrypts the next w words with SEAL. */
void seal_encrypt(seal_ctx *c, unsigned long *data_ptr, int w){
    int i;

    for(i=0;i<w;i++){
        if(c->ks_pos>=WORDS_PER_SEAL_CALL) seal_refill_buffer(c);
        data_ptr[i]^=c->ks_buf[c->ks_pos];
        c->ks_pos++;
    }
}

void seal_decrypt(seal_ctx *c, unsigned long *data_ptr, int w) {
    seal_encrypt(c,data_ptr,w);
}

void seal_resynch(seal_ctx *c, unsigned long synch_word){
    c->counter = synch_word;
    c->ks_pos = WORDS_PER_SEAL_CALL;
}
#endif //USE_SEAL2
//=============================================================================================================================

//=============================================================================================================================
#ifdef USE_FEAL8

typedef unsigned long HalfWord ;

typedef unsigned int QuarterWord ;

QuarterWord K[16] ;
HalfWord K89, K1011, K1213, K1415 ;

void feal8_Decrypt( ByteType *Cipher, ByteType *Plain )
/*
     Decrypt a block, using the last key set.
*/
{
    HalfWord L, R, NewL ;
    int r ;
    HalfWord MakeH1( ByteType * ) ;
    HalfWord f( HalfWord, QuarterWord ) ;
    void DissH1( HalfWord, ByteType * ) ;

    R = MakeH1( Cipher ) ;
    L = MakeH1( Cipher+4 ) ;
    R ^= K1213 ;
    L ^= K1415 ;
    L ^= R ;

    for ( r = 7 ; r >= 0 ; --r )
    {
     NewL = R ^ f( L, K[r] ) ;
     R = L ;
     L = NewL ;
    }

    R ^= L ;
    R ^= K1011 ;
    L ^= K89 ;

    DissH1( L, Plain ) ;
    DissH1( R, Plain + 4 ) ;
}

void DissH1( HalfWord H, ByteType *D )
/*
     Disassemble the given halfword into 4 bytes.
*/
{
    union {
     HalfWord All ;
     ByteType Byte[4] ;
    } T ;

    T.All = H ;
    *D++ = T.Byte[0] ;
    *D++ = T.Byte[1] ;
    *D++ = T.Byte[2] ;
    *D   = T.Byte[3] ;
}

void DissQ1( QuarterWord Q, ByteType *B )
/*
     Disassemble a quarterword into two Bytes.
*/
{
    union {
     QuarterWord All ;
     ByteType Byte[2] ;
    } QQ ;

    QQ.All = Q ;
    *B++ = QQ.Byte[0] ;
    *B   = QQ.Byte[1] ;
}

void feal8_Encrypt( ByteType *Plain, ByteType *Cipher )
/*
     Encrypt a block, using the last key set.
*/
{
    HalfWord L, R, NewR ;
    int r ;
    HalfWord MakeH1( ByteType * ) ;
    HalfWord f( HalfWord, QuarterWord ) ;
    void DissH1( HalfWord, ByteType * ) ;

    L = MakeH1( Plain ) ;
    R = MakeH1( Plain+4 ) ;
    L ^= K89 ;
    R ^= K1011 ;
    R ^= L ;

    for ( r = 0 ; r < 8 ; ++r )
    {
     NewR = L ^ f( R, K[r] ) ;
     L = R ;
     R = NewR ;
    }

    L ^= R ;
    R ^= K1213 ;
    L ^= K1415 ;

    DissH1( R, Cipher ) ;
    DissH1( L, Cipher + 4 ) ;
}

HalfWord f( HalfWord AA, QuarterWord BB )
/*
     Evaluate the f function.
*/
{
    ByteType f1, f2 ;
    union {
     unsigned long All ;
     ByteType Byte[4] ;
    } RetVal, A ;
    union {
     unsigned int All ;
     ByteType Byte[2] ;
    } B ;
    ByteType S0( ByteType, ByteType ) ;
    ByteType S1( ByteType, ByteType ) ;

    A.All = AA ;
    B.All = BB ;
    f1 = A.Byte[1] ^ B.Byte[0] ^ A.Byte[0] ;
    f2 = A.Byte[2] ^ B.Byte[1] ^ A.Byte[3] ;
    f1 = S1( f1, f2 ) ;
    f2 = S0( f2, f1 ) ;
    RetVal.Byte[1] = f1 ;
    RetVal.Byte[2] = f2 ;
    RetVal.Byte[0] = S0( A.Byte[0], f1 ) ;
    RetVal.Byte[3] = S1( A.Byte[3], f2 ) ;
    return RetVal.All ;
}

HalfWord FK( HalfWord AA, HalfWord BB )
/*
     Evaluate the FK function.
*/
{
    ByteType FK1, FK2 ;
    union {
     unsigned long All ;
     ByteType Byte[4] ;
    } RetVal, A, B ;
    ByteType S0( ByteType, ByteType ) ;
    ByteType S1( ByteType, ByteType ) ;

    A.All = AA ;
    B.All = BB ;
    FK1 = A.Byte[1] ^ A.Byte[0] ;
    FK2 = A.Byte[2] ^ A.Byte[3] ;
    FK1 = S1( FK1, FK2 ^ B.Byte[0] ) ;
    FK2 = S0( FK2, FK1 ^ B.Byte[1] ) ;
    RetVal.Byte[1] = FK1 ;
    RetVal.Byte[2] = FK2 ;
    RetVal.Byte[0] = S0( A.Byte[0], FK1 ^ B.Byte[2] ) ;
    RetVal.Byte[3] = S1( A.Byte[3], FK2 ^ B.Byte[3] ) ;
    return RetVal.All ;
}

HalfWord MakeH1( ByteType *B )
/*
     Assemble a HalfWord from the four bytes provided.
*/
{
    union {
     unsigned long All ;
     ByteType Byte[4] ;
    } RetVal ;

    RetVal.Byte[0] = *B++ ;
    RetVal.Byte[1] = *B++ ;
    RetVal.Byte[2] = *B++ ;
    RetVal.Byte[3] = *B ;
    return RetVal.All ;
}

HalfWord MakeH2( QuarterWord *Q )
/*
     Make a halfword from the two quarterwords given.
*/
{
    ByteType B[4] ;
    void DissQ1( QuarterWord, ByteType * ) ;

    DissQ1( *Q++, B ) ;
    DissQ1( *Q, B+2 ) ;
    return MakeH1( B ) ;
}

ByteType Rot2( ByteType X )
/*
     Evaluate the Rot2 function.
*/
{
    static int First = 1 ;
    static ByteType RetVal[ 256 ] ;

    if ( First )
    {
     int i, High, Low ;
     for ( i = 0, High = 0, Low = 0 ; i < 256 ; ++i )
     {
         RetVal[ i ] = High + Low ;
         High += 4 ;
         if ( High > 255 )
         {
          High = 0 ;
          ++Low ;
         }
     }
     First = 0 ;
    }
    return RetVal[ X ] ;
}

ByteType S0( ByteType X1, ByteType X2 )
{
    ByteType Rot2( ByteType X ) ;

    return Rot2( ( X1 + X2 ) & 0xff ) ;
}

ByteType S1( ByteType X1, ByteType X2 )
{
    ByteType Rot2( ByteType X ) ;

    return Rot2( ( X1 + X2 + 1 ) & 0xff ) ;
}

void feal8_SetKey( ByteType *KP )
/*
     KP points to an array of 8 bytes.
*/
{
    union {
     HalfWord All ;
     ByteType Byte[4] ;
    } A, B, D, NewB ;
    union {
     QuarterWord All ;
     ByteType Byte[2] ;
    } Q ;
    int i ;
    QuarterWord *Out ;
    HalfWord FK( HalfWord, HalfWord ) ;
    HalfWord MakeH2( QuarterWord * ) ;

    A.Byte[0] = *KP++ ;
    A.Byte[1] = *KP++ ;
    A.Byte[2] = *KP++ ;
    A.Byte[3] = *KP++ ;
    B.Byte[0] = *KP++ ;
    B.Byte[1] = *KP++ ;
    B.Byte[2] = *KP++ ;
    B.Byte[3] = *KP ;
    D.All = 0 ;

    for ( i = 1, Out = K ; i <= 8 ; ++i )
    {
     NewB.All = FK( A.All, B.All ^ D.All ) ;
     D = A ;
     A = B ;
     B = NewB ;
     Q.Byte[0] = B.Byte[0] ;
     Q.Byte[1] = B.Byte[1] ;
     *Out++ = Q.All ;
     Q.Byte[0] = B.Byte[2] ;
     Q.Byte[1] = B.Byte[3] ;
     *Out++ = Q.All ;
    }
    K89 = MakeH2( K+8 ) ;
    K1011 = MakeH2( K+10 ) ;
    K1213 = MakeH2( K+12 ) ;
    K1415 = MakeH2( K+14 ) ;
}

#endif // USE_FEAL8
//=============================================================================================================================

#ifdef USE_MISTY

static byte  s7[] =
{
	0x1f, 0x24, 0x13, 0x6c, 0x37, 0x2e, 0x3f, 0x4a, 0x5d, 0x0f, 0x40, 0x56, 0x25, 0x51, 0x1c, 0x04,
		0x0b, 0x46, 0x20, 0x0d, 0x7b, 0x35, 0x44, 0x42, 0x2b, 0x1e, 0x41, 0x14, 0x4b, 0x79, 0x15, 0x6f,
		0x01, 0x6d, 0x6e, 0x63, 0x18, 0x77, 0x23, 0x05, 0x26, 0x76, 0x00, 0x31, 0x2d, 0x7a, 0x7f, 0x61,
		0x19, 0x12, 0x65, 0x2f, 0x30, 0x39, 0x08, 0x68, 0x5f, 0x78, 0x2a, 0x4c, 0x64, 0x45, 0x75, 0x3d,
		0x59, 0x48, 0x03, 0x57, 0x7c, 0x4f, 0x62, 0x3c, 0x1d, 0x21, 0x5e, 0x27, 0x6a, 0x70, 0x4d, 0x3a,
		0x1b, 0x32, 0x33, 0x5a, 0x3b, 0x10, 0x17, 0x54, 0x5b, 0x1a, 0x72, 0x73, 0x6b, 0x2c, 0x66, 0x49,
		0x0e, 0x55, 0x09, 0x36, 0x74, 0x0c, 0x67, 0x53, 0x28, 0x0a, 0x7e, 0x38, 0x02, 0x07, 0x60, 0x29,
		0x50, 0x22, 0x11, 0x06, 0x47, 0x16, 0x52, 0x4e, 0x71, 0x3e, 0x69, 0x43, 0x34, 0x5c, 0x58, 0x7d
};
static u4  s9[] =
{
	0x03d, 0x1d1, 0x080, 0x0a8, 0x057, 0x1b9, 0x162, 0x148, 0x0d9, 0x105, 0x062, 0x07a, 0x021, 0x1ff, 0x112, 0x108,
		0x149, 0x1c7, 0x174, 0x03e, 0x13b, 0x1b7, 0x08e, 0x1c6, 0x0ae, 0x010, 0x095, 0x1ef, 0x04e, 0x0f2, 0x1fd, 0x085,
		0x0c7, 0x14a, 0x037, 0x07e, 0x0eb, 0x164, 0x193, 0x1d8, 0x0a3, 0x11e, 0x055, 0x02c, 0x01d, 0x1a2, 0x163, 0x118,

		0x001, 0x09d, 0x0f8, 0x1a0, 0x16d, 0x1f3, 0x01c, 0x146, 0x07d, 0x0d1, 0x082, 0x1ea, 0x183, 0x12d, 0x0f4, 0x19e,
		0x1d3, 0x0dd, 0x1e2, 0x128, 0x1e0, 0x0ec, 0x059, 0x091, 0x011, 0x12f, 0x026, 0x0dc, 0x0b0, 0x18c, 0x10f, 0x1f7,
		0x0e7, 0x16c, 0x0b6, 0x0f9, 0x0d8, 0x151, 0x101, 0x14c, 0x103, 0x0b8, 0x154, 0x12b, 0x1ae, 0x017, 0x071, 0x00c,
		0x047, 0x058, 0x07f, 0x1a4, 0x134, 0x129, 0x084, 0x15d, 0x19d, 0x1b2, 0x1a3, 0x048, 0x07c, 0x051, 0x1ca, 0x023,
		0x1aa, 0x143, 0x17b, 0x056, 0x18d, 0x166, 0x0d4, 0x1fb, 0x14d, 0x194, 0x19a, 0x087, 0x1f8, 0x123, 0x0a7, 0x1b8,
		0x1c0, 0x0a9, 0x11d, 0x1b0, 0x1a6, 0x0cd, 0x0f3, 0x05c, 0x102, 0x05b, 0x1d9, 0x144, 0x1f6, 0x0ad, 0x0a5, 0x03a,
		0x00e, 0x1f0, 0x077, 0x04d, 0x17a, 0x086, 0x08b, 0x0b3, 0x171, 0x0bf, 0x10e, 0x104, 0x097, 0x15b, 0x160, 0x168,
		0x065, 0x068, 0x099, 0x150, 0x008, 0x007, 0x17c, 0x0b7, 0x024, 0x019, 0x0de, 0x127, 0x0db, 0x0e4, 0x1a9, 0x052,
		0x109, 0x090, 0x19c, 0x1c1, 0x028, 0x1b3, 0x135, 0x16a, 0x176, 0x0df, 0x1e5, 0x188, 0x0c5, 0x16e, 0x1de, 0x1b1,
		0x0c3, 0x1df, 0x036, 0x0ee, 0x1ee, 0x0f0, 0x093, 0x049, 0x09a, 0x1b6, 0x069, 0x081, 0x125, 0x00b, 0x05e, 0x0b4,
		0x018, 0x177, 0x064, 0x0cf, 0x06d, 0x100, 0x199, 0x130, 0x15a, 0x005, 0x120, 0x1bb, 0x1bd, 0x0e0, 0x04f, 0x0d6,
		0x1c3, 0x0cb, 0x153, 0x19f, 0x1e3, 0x0e9, 0x0fb, 0x035, 0x181, 0x0b9, 0x117, 0x1eb, 0x133, 0x009, 0x02d, 0x0d3,
		0x0fd, 0x0f6, 0x0a0, 0x16f, 0x083, 0x08a, 0x156, 0x09b, 0x13c, 0x107, 0x167, 0x098, 0x1d0, 0x1e9, 0x003, 0x1fe,
		0x0bd, 0x122, 0x089, 0x0d2, 0x18f, 0x012, 0x033, 0x06a, 0x142, 0x0ed, 0x170, 0x11b, 0x0e2, 0x14f, 0x158, 0x131,
		0x147, 0x05d, 0x113, 0x1cd, 0x079, 0x161, 0x1a5, 0x179, 0x09e, 0x1b4, 0x0cc, 0x022, 0x132, 0x01a, 0x0e8, 0x004,
		0x187, 0x1ed, 0x197, 0x039, 0x1bf, 0x1d7, 0x027, 0x18b, 0x0c6, 0x09c, 0x0d0, 0x14e, 0x06c, 0x034, 0x1f2, 0x06e,
		0x0ca, 0x025, 0x0ba, 0x191, 0x0fe, 0x013, 0x106, 0x02f, 0x1ad, 0x172, 0x1db, 0x0c0, 0x10b, 0x1d6, 0x0f5, 0x1ec,
		0x10d, 0x076, 0x114, 0x1ab, 0x075, 0x10c, 0x1e4, 0x159, 0x054, 0x11f, 0x04b, 0x0c4, 0x1be, 0x0f7, 0x029, 0x0a4,
		0x0bc, 0x0c2, 0x0c9, 0x173, 0x189, 0x1f5, 0x074, 0x1cc, 0x1e6, 0x1a8, 0x195, 0x01f, 0x041, 0x00d, 0x1ba, 0x032,
		0x0d7, 0x0bb, 0x066, 0x1ce, 0x0fc, 0x092, 0x1c5, 0x06f, 0x016, 0x04a, 0x0a1, 0x139, 0x0af, 0x0f1, 0x190, 0x00a,
		0x13d, 0x1a7, 0x165, 0x03b, 0x042, 0x0da, 0x192, 0x0ce, 0x0c1, 0x06b, 0x09f, 0x1f1, 0x12c, 0x184, 0x0fa, 0x196,
		0x141, 0x03c, 0x1f9, 0x140, 0x02a, 0x155, 0x11a, 0x1a1, 0x198, 0x0d5, 0x126, 0x1af, 0x061, 0x12e, 0x157, 0x1dc,
		0x072, 0x18a, 0x0aa, 0x096, 0x115, 0x0ef, 0x045, 0x07b, 0x08d, 0x145, 0x053, 0x05f, 0x178, 0x0b2, 0x02e, 0x020,
		0x1d5, 0x03f, 0x1c9, 0x1e7, 0x1ac, 0x044, 0x038, 0x014, 0x0b1, 0x16b, 0x0ab, 0x0b5, 0x05a, 0x182, 0x1c8, 0x1d4,
		0x1cb, 0x136, 0x17f, 0x046, 0x0e1, 0x01e, 0x1dd, 0x0e6, 0x137, 0x1fa, 0x185, 0x08c, 0x08f, 0x040, 0x1b5, 0x0be,
		0x13f, 0x1c4, 0x12a, 0x015, 0x006, 0x0ff, 0x19b, 0x0a6, 0x043, 0x088, 0x050, 0x15f, 0x1e8, 0x121, 0x073, 0x17e,
		0x14b, 0x152, 0x1d2, 0x00f, 0x02b, 0x030, 0x13a, 0x0e5, 0x111, 0x138, 0x18e, 0x063, 0x0e3, 0x0c8, 0x1f4, 0x01b,
		0x1e1, 0x169, 0x17d, 0x031, 0x180, 0x10a, 0x094, 0x1da, 0x186, 0x13e, 0x11c, 0x060, 0x175, 0x1cf, 0x067, 0x119,
		0x078, 0x000, 0x0ac, 0x110, 0x15e, 0x124, 0x002, 0x1bc, 0x0a2, 0x0ea, 0x070, 0x1fc, 0x116, 0x15c, 0x04c, 0x1c2
};

u4 fi( u4  fi_in, u4  fi_key)
{
	u4  d9, d7;

	d9 = (fi_in >> 7) & 0x1ff;
	d7 = fi_in & 0x7f;
	d9 = s9[d9] ^ d7;
	d7 = (s7[d7] ^ d9) & 0x7f;

	d7 = d7 ^ ((fi_key >> 9) & 0x7f);
	d9 = d9 ^ (fi_key & 0x1ff);
	d9 = s9[d9] ^ d7;
	return ((d7<<9) | d9);
}


u4  fo(u4  *ek, u4  fo_in, byte k)
{
	u4  t0, t1;
	t0 = (fo_in >> 16);
	t1 = fo_in & 0xFFFF;
	t0 ^= ek[k];
	t0 = fi(t0, ek[((k+5)%8) + 8]);
	t0 ^= t1;
	t1 ^= ek[(k+2)%8];
	t1 = fi(t1,ek[((k+1)%8) + 8]);
	t1 ^= t0;
	t0 ^= ek[(k+7)%8];
	t0 = fi(t0, ek[((k+3)%8)+8]);
	t0 ^= t1;
	t1 ^=  ek[(k+4)%8];
	return ( (t1<<16) | t0 );
}


u4  fl(u4  *ek, u4  fl_in, byte k)
{
	u4  d0, d1;
	byte t;

	d0 = (fl_in >> 16); 
	d1 = fl_in & 0xffff;
	if ( k % 2 ) {
		t=(k-1)/2;
		d1 = d1 ^ (d0 & ek[((t+2)%8)+8]);
		d0 = d0 ^ (d1 | ek[(t+4)%8]);
	}
	else {
		t=k/2;
		d1 = d1 ^ (d0 & ek[t]);
		d0 = d0 ^ (d1 | ek[((t+6)%8)+8]);
	}
	return ((d0<<16) | d1);
}


u4  flinv(u4  *ek, u4  fl_in, byte k)
{
	u4  d0, d1;
	byte t;

	d0 = (fl_in >> 16);
	d1 = fl_in & 0xffff;

	if ( k % 2 ) {
		t= (k-1)/2;
		d0 = d0 ^ (d1 | ek[(t+4)%8]);
		d1 = d1 ^ (d0 & ek[((t+2)%8)+8]);
	}
	else {
		t = k/2;
		d0 = d0 ^ (d1 | ek[((t+6)%8)+8]);
		d1 = d1 ^ (d0 & ek[t]);
	}
	return ((d0<<16) | d1);
}

void misty1_encrypt_block(u4  *ek, u4  p[2], u4  c[2])
{
	u4  d0, d1;

	d0 = p[0];
	d1 = p[1];

	/* 0 round */
	d0 = fl(ek,d0,0);
	d1=fl(ek,d1,1);
	d1 = d1 ^fo(ek,d0,0);

	/* 1 */
	d0 = d0^fo(ek,d1,1);

	/* 2 */
	d0 = fl(ek,d0,2);
	d1=fl(ek,d1,3);
	d1 = d1 ^fo(ek,d0,2);

	/* 3 */
	d0 = d0^fo(ek,d1,3);

	/* 4 */
	d0 = fl(ek,d0,4);
	d1=fl(ek,d1,5);
	d1 = d1 ^fo(ek,d0,4);


	/* 5 */
	d0 = d0^fo(ek,d1,5);

	/* 6 */
	d0 = fl(ek,d0,6);
	d1=fl(ek,d1,7);
	d1 = d1 ^fo(ek,d0,6);


	/* 7 */
	d0 = d0^fo(ek,d1,7);

	/* 8 */
	d0 = fl(ek,d0,8);
	d1=fl(ek,d1,9);

	/* round finished */
	c[0] = d1;
	c[1]= d0;
}


void misty1_decrypt_block(u4  *ek,u4  c[2], u4  p[2])
{
	u4  d0, d1;

	d0 = c[1];
	d1 = c[0];
	d0 = flinv(ek,d0, 8);
	d1 = flinv(ek,d1, 9);
	d0 = d0 ^ fo(ek,d1, 7);
	d1 = d1 ^ fo(ek,d0, 6);
	d0 = flinv(ek,d0, 6);
	d1 = flinv(ek,d1, 7);
	d0 = d0 ^ fo(ek,d1, 5);
	d1 = d1 ^ fo(ek,d0, 4);
	d0 = flinv(ek,d0, 4);
	d1 = flinv(ek,d1, 5);
	d0 = d0 ^ fo(ek,d1, 3);
	d1 = d1 ^ fo(ek,d0, 2);
	d0 = flinv(ek,d0, 2);
	d1 = flinv(ek,d1, 3);
	d0 = d0 ^ fo(ek,d1, 1);
	d1 = d1 ^ fo(ek,d0, 0);
	d0 = flinv(ek,d0, 0);
	d1 = flinv(ek,d1, 1);
	p[0] = d0;
	p[1] = d1;
}

static void bcopy_u4_byte(u4 k, byte * b) { 
	b[3]=(k>>24)&0xFF;
	b[2]=(k>>16)&0xFF;
	b[1]=(k>>8)&0xFF;
	b[0]= k &0xFF;
}

void misty1_keyinit(u4  *ek, u4  *k)
{
	int i;
	byte key[16];

	bcopy_u4_byte(k[0],(byte *)(&key[0]));
	bcopy_u4_byte(k[1],(byte *)(&key[4]));
	bcopy_u4_byte(k[2],(byte *)(&key[8]));
	bcopy_u4_byte(k[3],(byte *)(&key[12]));

	memset(ek,0,MISTY1_KEYSIZE*sizeof(u4));

	for(i=0; i < 8 ; i++) {
		ek[i] = (key[i*2]*256) + (key[(i*2) +1]);
	}

	for (i=0 ; i < 8 ; i++) {
		ek[i+8] = fi(ek[i],ek[(i+1)%8]);
		ek[i+16] = ek[i+8] & 0x1ff;
		ek[i+24] = ek[i+8] >> 9;
	}
}

void misty1_key_destroy(u4  *ek)
{
	memset(ek,0,MISTY1_KEYSIZE*sizeof(u4));
}

#endif // USE_MISTY

//=============================================================================================================================