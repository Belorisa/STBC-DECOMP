/*
===============================================================================

	TGEncrypt.cpp

===============================================================================
*/

#include <string.h>

#include "TGEncrypt.h"

// The key every network starts with (name invented).
#define TGENCRYPT_KEY		"AlbyRules!"

// PC1's key length in bytes (80 bits) (name invented).
#define TGENCRYPT_KEY_LENGTH	10

/*
================
TGEncrypt::Init

Clears the state and installs the key.
================
*/
// FUNCTION: STBC 0x006c2280
void TGEncrypt::Init( void ) {
	memset( key, 0, TGENCRYPT_KEY_LENGTH );
	ax = 0;
	bx = 0;
	cx = 0;
	dx = 0;
	si = 0;
	tmp = 0;
	x1a2 = 0;
	x1a0[0] = 0;
	x1a0[1] = 0;
	x1a0[2] = 0;
	x1a0[3] = 0;
	x1a0[4] = 0;
	res = 0;
	i = 0;
	inter = 0;
	cfc = 0;
	cfd = 0;
	c = 0;
	strcpy( (char *)key, TGENCRYPT_KEY );
}

/*
================
TGEncrypt::Assemble

Runs the five rounds, each key word chained from the last and two key bytes,
and leaves their combined output in inter.
================
*/
// FUNCTION: STBC 0x006c22f0
void TGEncrypt::Assemble( void ) {
	x1a0[0] = ( key[0] * 256 ) + key[1];
	Code();
	inter = res;

	x1a0[1] = x1a0[0] ^ ( ( key[2] * 256 ) + key[3] );
	Code();
	inter = inter ^ res;

	x1a0[2] = x1a0[1] ^ ( ( key[4] * 256 ) + key[5] );
	Code();
	inter = inter ^ res;

	x1a0[3] = x1a0[2] ^ ( ( key[6] * 256 ) + key[7] );
	Code();
	inter = inter ^ res;

	x1a0[4] = x1a0[3] ^ ( ( key[8] * 256 ) + key[9] );
	Code();
	inter = inter ^ res;

	i = 0;
}

/*
================
TGEncrypt::Code

One round: the linear congruential step of PC1 on x1a0[i].
================
*/
// FUNCTION: STBC 0x006c23c0
void TGEncrypt::Code( void ) {
	dx = x1a2 + i;
	ax = x1a0[i];
	cx = 0x015a;
	bx = 0x4e35;

	tmp = ax;
	ax = si;
	si = tmp;

	tmp = ax;
	ax = dx;
	dx = tmp;

	if ( ax != 0 ) {
		ax = ax * bx;
	}

	tmp = ax;
	ax = cx;
	cx = tmp;

	if ( ax != 0 ) {
		ax = ax * si;
		cx = ax + cx;
	}

	tmp = ax;
	ax = si;
	si = tmp;
	ax = ax * bx;
	dx = cx + dx;

	ax = ax + 1;

	x1a2 = dx;
	x1a0[i] = ax;

	res = ax ^ dx;
	i = i + 1;
}

/*
================
TGEncrypt::Encrypt

Encrypts the buffer in place from a fresh state: each plaintext byte is
mixed into the key, then xored with the keystream.
================
*/
// FUNCTION: STBC 0x006c2490
bool TGEncrypt::Encrypt( char *buffer, int length ) {
	Init();
	for ( int n = 0; n < length; n++ ) {
		c = buffer[n];
		Assemble();
		cfc = inter >> 8;
		cfd = inter & 255;

		for ( int compte = 0; compte < TGENCRYPT_KEY_LENGTH; compte++ ) {
			key[compte] = key[compte] ^ c;
		}

		c = c ^ ( cfc ^ cfd );
		buffer[n] = c;
	}
	return true;
}

/*
================
TGEncrypt::Decrypt

The inverse of Encrypt: each byte is xored with the keystream, then the
plaintext is mixed into the key.
================
*/
// FUNCTION: STBC 0x006c2520
bool TGEncrypt::Decrypt( char *buffer, int length ) {
	Init();
	for ( int n = 0; n < length; n++ ) {
		c = buffer[n];
		Assemble();
		cfc = inter >> 8;
		cfd = inter & 255;

		c = c ^ ( cfc ^ cfd );

		for ( int compte = 0; compte < TGENCRYPT_KEY_LENGTH; compte++ ) {
			key[compte] = key[compte] ^ c;
		}

		buffer[n] = c;
	}
	return true;
}
