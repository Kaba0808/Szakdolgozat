#ifndef SPECK_H
#define SPECK_H

/*
 * speck.h - SPECK 128/128 blokktitkosito
 *
 * Forras: NSA, "SIMON and SPECK Implementation Guide", v1.1 (2019. januar 15.),
 *   https://nsacyber.github.io/simon-speck/implementations/ImplementationGuide1.1.pdf
 * Szerzok: Ray Beaulieu, Douglas Shors, Jason Smith, Stefan Treatman-Clark,
 *   Bryan Weeks, Louis Wingers.
 * A forgatasok az utmutato 1., a korfuggveny makroi a 6. fejezetebol
 * (SPECK128 Reference Code) valok; a valtoztatasokat a speck.c eleje sorolja fel.
 */

#include <stdint.h>

#define u8  uint8_t
#define u32 uint32_t
#define u64 uint64_t

/* 64 bites forgatasok (az utmutato 1. fejezete) */
#define ROTL64(x,r) (((x)<<(r)) | ((x)>>(64-(r))))
#define ROTR64(x,r) (((x)>>(r)) | ((x)<<(64-(r))))

/* korfuggveny (titkositas) es inverze */
#define ER64(x,y,k) (x=ROTR64(x,8), x+=y, x^=(k), y=ROTL64(y,3), y^=x)
#define DR64(x,y,k) (y^=x, y=ROTR64(y,3), x^=(k), x-=y, x=ROTL64(x,8))

/* Speck128/128: 128 bites blokk es kulcs, 32 kor */
#define SPECK128_ROUNDS     32
#define SPECK128_BLOCK_SIZE 16
#define SPECK128_KEY_SIZE   16

/* szo alapu fuggvenyek (ezeket meri a main.c) */
void Speck128128KeySchedule(const u64 K[2], u64 rk[SPECK128_ROUNDS]);
void Speck128128Encrypt(const u64 Pt[2], u64 Ct[2], const u64 rk[SPECK128_ROUNDS]);
void Speck128128Decrypt(const u64 Ct[2], u64 Pt[2], const u64 rk[SPECK128_ROUNDS]);

/* bajt <-> 64 bites szo atalakitas (az utmutato 1. fejezete) */
void Words64ToBytes(const u64 words[], u8 bytes[], int numwords);
void BytesToWords64(const u8 bytes[], u64 words[], int numbytes);

/* bajttombos burkolok (a meresek nem hasznaljak) */
void speck128_encrypt_block(const u8 plaintext[16], u8 ciphertext[16], const u64 rk[SPECK128_ROUNDS]);
void speck128_decrypt_block(const u8 ciphertext[16], u8 plaintext[16], const u64 rk[SPECK128_ROUNDS]);

#endif /* SPECK_H */
