/*
 * text_hashing.c
 *
 *  Created on: Mar 19, 2026
 *      Author: adams
 */

#include "text_hashing.h"
#include "cmox_crypto.h"
#include "stdio.h"
#include "string.h"

//void text_hashing(void)
//{
//
//cmox_hash_retval_t retval;
//cmox_hash_retval_t retval_1;
//uint8_t data[] = "Siema, siema, nic nie potrzeba!";
//uint8_t key[]  = "1234567890";
//uint8_t hash[CMOX_SHA256_SIZE];
//size_t computed_size;
//uint8_t buffer[2*CMOX_SHA256_SIZE+1];
//
//if (cmox_initialize(NULL) != CMOX_INIT_SUCCESS)
//	Error_Handler();
//
///* Prepare first concatenated array: first half of key + data */
//size_t key_half = sizeof(key)/2; // includes null? careful: sizeof includes null
//if(key_half > 0) key_half--;     // adjust to exclude null terminator
//
//size_t data_len = strlen((char*)data);
//
//uint8_t data_key[key_half + data_len];  // allocate combined array
//memcpy(data_key, key, key_half);        // copy first half of key
//memcpy(data_key + key_half, data, data_len); // append data
//
///* First hash */
//retval_1 = cmox_hash_compute(CMOX_SHA256_ALGO,
//							 data_key, key_half + data_len,
//							 hash,
//							 CMOX_SHA256_SIZE,
//							 &computed_size);
//if(retval_1 != CMOX_HASH_SUCCESS)
//	Error_Handler();
//
///* Prepare second concatenated array: second half of key + first hash */
//size_t key_half2 = sizeof(key) - key_half - 1; // remaining bytes excluding null
//uint8_t data_key2[key_half2 + CMOX_SHA256_SIZE];
//memcpy(data_key2, key + key_half, key_half2);    // second half of key
//memcpy(data_key2 + key_half2, hash, CMOX_SHA256_SIZE); // append first hash
//
///* Second hash */
//retval = cmox_hash_compute(CMOX_SHA256_ALGO,
//						   data_key2, key_half2 + CMOX_SHA256_SIZE,
//						   hash,
//						   CMOX_SHA256_SIZE,
//						   &computed_size);
//
///* Verify API returned value */
//if (retval != CMOX_HASH_SUCCESS)
//	Error_Handler();
//
////print_s_lf("Input data (ASCII): %s (length=%d)\n\r", data, strlen((char*)data));
////btox(buffer, data, strlen((char*)data));
////print_s_lf("Input data (hex) : %s\n\r", buffer);
////
////print_s_lf("Hash (ASCII): %s\n\r", hash);    // risky!!! null-
////btox(buffer, hash, CMOX_SHA256_SIZE);
////print_s_lf("Hash (hex) : %s\n\r", buffer);
//
//btox(buffer, data, strlen((char*)data));
//print_s("Input data (ASCII): ");
//print_s((char*)data);
//print_s(" (length=");
//char lenbuf[10];
//sprintf(lenbuf, "%d", (int)strlen((char*)data));
//print_s(lenbuf);
//print_s(")\r\n");
//
//print_s("Input data (hex) : ");
//print_s((char*)buffer);
//print_s("\r\n");
//
//print_s("Hash (ASCII): ");
//print_s((char*)hash);
//print_s("\r\n");
//
//btox(buffer, hash, CMOX_SHA256_SIZE);
//print_s("Hash (hex) : ");
//print_s((char*)buffer);
//print_s("\r\n");
//
//}

//void text_hashing(void)
//{
//    cmox_hash_retval_t retval;
//    cmox_hash_retval_t retval_1;
//    uint8_t data[] = "Siema, siema, nic nie potrzeba!";
//    uint8_t key[]  = "1234567890";
//    uint8_t hash[CMOX_SHA256_SIZE];
//    size_t computed_size;
//    uint8_t buffer[2*CMOX_SHA256_SIZE+1];
//    char lenbuf[10];
//
//    if (cmox_initialize(NULL) != CMOX_INIT_SUCCESS)
//        Error_Handler();
//
//    // First half of key + data
//    size_t key_half = (sizeof(key) - 1) / 2; // exclude null terminator
//    size_t data_len = strlen((char*)data);
//
//    uint8_t data_key[key_half + data_len];
//    memcpy(data_key, key, key_half);
//    memcpy(data_key + key_half, data, data_len);
//
//    // First hash
//    retval_1 = cmox_hash_compute(CMOX_SHA256_ALGO,
//                                 data_key, key_half + data_len,
//                                 hash,
//                                 CMOX_SHA256_SIZE,
//                                 &computed_size);
//    if (retval_1 != CMOX_HASH_SUCCESS)
//        Error_Handler();
//
//    // Second half of key + first hash
//    size_t key_half2 = (sizeof(key) - 1) - key_half;
//    uint8_t data_key2[key_half2 + CMOX_SHA256_SIZE];
//    memcpy(data_key2, key + key_half, key_half2);
//    memcpy(data_key2 + key_half2, hash, CMOX_SHA256_SIZE);
//
//    // Second hash
//    retval = cmox_hash_compute(CMOX_SHA256_ALGO,
//                               data_key2, key_half2 + CMOX_SHA256_SIZE,
//                               hash,
//                               CMOX_SHA256_SIZE,
//                               &computed_size);
//    if (retval != CMOX_HASH_SUCCESS)
//        Error_Handler();
//
//    // Print input and hash
//    btox(buffer, data, data_len);
//    print_s("Input data (ASCII): ");
//    print_s((char*)data);
//    print_s(" (length=");
//    sprintf(lenbuf, "%d", (int)data_len);
//    print_s(lenbuf);
//    print_s(")\r\n");
//
//    print_s("Input data (hex) : ");
//    print_s((char*)buffer);
//    print_s("\r\n");
//
//    print_s("Hash (ASCII): ");
//    print_s((char*)hash); // may contain non-printable bytes
//    print_s("\r\n");
//
//    btox(buffer, hash, CMOX_SHA256_SIZE);
//    print_s("Hash (hex) : ");
//    print_s((char*)buffer);
//    print_s("\r\n");
//}
//
//
//void text_hashing(void){
//
//	cmox_cbc_handle_t Cbc_txt;
//	#define CHUNK_SIZE 4u /* Chunk size (in bytes) when data to encrypt or decrypt are processed by blocks */
//
//	const uint8_t Key[] =
//	{
//		0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
//	};
//	const uint8_t IV[] =
//	{
//		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
//	};
//	const uint8_t Plaintext[] =
//	{
//		0x6b, 0xc1, 0xbe, 0xe2, 0xe2, 0x40, 0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
//		0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c, 0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
//		0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11, 0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
//		0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17, 0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10
//	};
//	const uint8_t Expected_Ciphertext[] =
//	{
//		0x76, 0x49, 0xab, 0xac, 0x81, 0x19, 0xb2, 0x46, 0xce, 0xe9, 0x8e, 0x9b, 0x12, 0xe9, 0x19, 0xd0,
//		0x7a, 0x0b, 0x46, 0x6e, 0xb8, 0x50, 0x72, 0x19, 0xee, 0x95, 0xdb, 0x11, 0x3a, 0x91, 0x76, 0x87,
//		0x1b, 0x0e, 0x3d, 0x55, 0x3b, 0x0c, 0x0d, 0x01, 0x0a, 0x71, 0x6e, 0xe0, 0x30, 0x75, 0x86, 0xe1
//	};
//
//	/* Computed data buffer */
//	uint8_t Computed_Ciphertext[sizeof(Expected_Ciphertext)];
//	uint8_t Computed_Plaintext[sizeof(Plaintext)];
//
//	cmox_cipher_retval_t retval;
//	size_t computet_size;
//	cmox_cipher_handle_t *cipher_ctx;
//
//	uint32_t index;
//
//	cipher_ctx = cmox_cbc_construct(&Cbc_Ctx, CMOX_AES_CBC_ENC);
//	if (cipher_ctx == NULL)
//	{
//	  Error_Handler();
//	}
//
//	/* Initialize the cipher context */
//	retval = cmox_cipher_init(cipher_ctx);
//	if (retval != CMOX_CIPHER_SUCCESS)
//	{
//	  Error_Handler();
//	}
//
//	/* Setup of the encryption key into the context */
//	retval = cmox_cipher_setKey(cipher_ctx, Key, sizeof(Key));
//	if (retval != CMOX_CIPHER_SUCCESS)
//	{
//	  Error_Handler();
//	}
//
//	/* Setup of the Initialization Vector (IV) into the context */
//	retval = cmox_cipher_setIV(cipher_ctx, IV, sizeof(IV));
//	if (retval != CMOX_CIPHER_SUCCESS)
//	{
//	  Error_Handler();
//	}
//
//	for (index = 0; index < (sizeof(Plaintext) - CHUNK_SIZE); index += CHUNK_SIZE)
//	{
//	  retval = cmox_cipher_append(cipher_ctx,
//	                             &Plaintext[index], CHUNK_SIZE,       /* Chunk of plain */
//	                             Computed_Ciphertext, &computed_size); /* Data buffer to of ciphertext */
//
//	  /* Verify API returned value */
//	  if (retval != CMOX_CIPHER_SUCCESS)
//	  {
//	    Error_Handler();
//	  }
//
//	  /* Verify generated data size is the expected one */
//	  if (computed_size != CHUNK_SIZE)
//	  {
//	    Error_Handler();
//	  }
//
//	  /* Verify generated data are the expected ones */
//	  if (memcmp(&Expected_Ciphertext[index], Computed_Ciphertext, computed_size) != 0)
//	  {
//	    Error_Handler();
//	  }
//	}
//
//	if (index < sizeof(Plaintext))
//	{
//	  retval = cmox_cipher_append(cipher_ctx,
//	                             &Plaintext[index],
//	                             sizeof(Plaintext) - index,        /* Last part of */
//	                             Computed_Ciphertext, &computed_size); /* Data buffer f part of ciph */
//
//	  /* Verify API returned value */
//	  if (retval != CMOX_CIPHER_SUCCESS)
//	  {
//	    Error_Handler();
//	  }
//
//	  /* Verify generated data size is the expected one */
//	  if (computed_size != (sizeof(Plaintext) - index))
//	  {
//	    Error_Handler();
//	  }
//
//	  /* Verify generated data are the expected ones */
//	  if (memcmp(&Expected_Ciphertext[index], Computed_Ciphertext, computed_size) != 0)
//	  {
//	    Error_Handler();
//	  }
//	}
//
//	/* Cleanup the context */
//	retval = cmox_cipher_cleanup(cipher_ctx);
//	if (retval != CMOX_CIPHER_SUCCESS)
//	{
//	  Error_Handler();
//	}
//
//}

void text_hashing(void) {
    cmox_cbc_handle_t Cbc_txt;   // your handle
    #define CHUNK_SIZE 48u

    const uint8_t Key[] =
    {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t IV[] =
    {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    const uint8_t Plaintext[] =
    {
        0x6b, 0xc1, 0xbe, 0xe2, 0xe2, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
        0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c,
        0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
        0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11,
        0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
        0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17,
        0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10
    };

    const uint8_t Expected_Ciphertext[] =
    {
        0x76, 0x49, 0xab, 0xac, 0x81, 0x19, 0xb2, 0x46,
        0xce, 0xe9, 0x8e, 0x9b, 0x12, 0xe9, 0x19, 0xd0,
        0x7a, 0x0b, 0x46, 0x6e, 0xb8, 0x50, 0x72, 0x19,
        0xee, 0x95, 0xdb, 0x11, 0x3a, 0x91, 0x76, 0x87,
        0x1b, 0x0e, 0x3d, 0x55, 0x3b, 0x0c, 0x0d, 0x01,
        0x0a, 0x71, 0x6e, 0xe0, 0x30, 0x75, 0x86, 0xe1
    };

    uint8_t Computed_Ciphertext[sizeof(Expected_Ciphertext)];
    uint8_t Computed_Plaintext[sizeof(Plaintext)];

    uint8_t buffer[2*CMOX_SHA256_SIZE+1];
    size_t computed_size;
    cmox_cipher_retval_t retval;
    cmox_cipher_handle_t *cipher_ctx;
    uint32_t index;

    cipher_ctx = cmox_cbc_construct(&Cbc_txt, CMOX_AES_CBC_ENC);
    if(cipher_ctx == NULL) Error_Handler();

    retval = cmox_cipher_init(cipher_ctx);
    if(retval != CMOX_CIPHER_SUCCESS) Error_Handler();

    retval = cmox_cipher_setKey(cipher_ctx, Key, sizeof(Key));
    if(retval != CMOX_CIPHER_SUCCESS) Error_Handler();

    retval = cmox_cipher_setIV(cipher_ctx, IV, sizeof(IV));
    if(retval != CMOX_CIPHER_SUCCESS) Error_Handler();

	for (index = 0; index < (sizeof(Plaintext) - CHUNK_SIZE); index += CHUNK_SIZE)
	{

	  print_s("TRY0\n");

	  retval = cmox_cipher_append(cipher_ctx,
								 &Plaintext[index], CHUNK_SIZE,       /* Chunk of plain */
								 Computed_Ciphertext, &computed_size); /* Data buffer to of ciphertext */

	  print_s("TRY1\n");

	  /* Verify API returned value */
	  if (retval != CMOX_CIPHER_SUCCESS)
	  {
		Error_Handler();
	  }

	  print_s("TR2\n");

	  /* Verify generated data size is the expected one */
	  if (computed_size != CHUNK_SIZE)
	  {
		Error_Handler();
	  }

	  print_s("TRY3\n");

	  /* Verify generated data are the expected ones */
	  if (memcmp(&Expected_Ciphertext[index], Computed_Ciphertext, computed_size) != 0)
	  {
		Error_Handler();
	  }

	  print_s("TRY4\n");
	}

    print_s("test_6");

    if(index < sizeof(Plaintext)) {
        retval = cmox_cipher_append(cipher_ctx,
                                    &Plaintext[index], sizeof(Plaintext)-index,
                                    Computed_Ciphertext, &computed_size);
        if(retval != CMOX_CIPHER_SUCCESS) Error_Handler();
        if(computed_size != (sizeof(Plaintext)-index)) Error_Handler();
        if(memcmp(&Expected_Ciphertext[index], Computed_Ciphertext, computed_size) != 0)
            Error_Handler();
    }

    retval = cmox_cipher_cleanup(cipher_ctx);
    if(retval != CMOX_CIPHER_SUCCESS) Error_Handler();

    // Print results
    btox(buffer, Computed_Ciphertext, sizeof(Computed_Ciphertext));
    print_s("AES-CBC Encrypted (hex): ");
    print_s((char*)buffer);
    print_s("\r\n");

    print_s("AES-CBC Encrypted (ASCII, raw bytes may be non-printable): ");
    for(uint32_t i=0; i<sizeof(Computed_Ciphertext); i++) {
        char c = Computed_Ciphertext[i];
        if(c >= 32 && c <= 126) print_s(&c); // printable
        else print_s("."); // non-printable placeholder
    }
    print_s("\r\n");
}

void btox(uint8_t *hexbuf, const uint8_t *binbuf, int n)
{
  n *= 2;
  hexbuf[n] = 0x00;
  const char hex[] = "0123456789abcdef";
  while (--n >= 0)
	  hexbuf[n] = hex[(binbuf[n>>1] >> ((1 - (n&1)) << 2)) & 0xF];
}
