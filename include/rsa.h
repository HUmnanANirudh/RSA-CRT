#ifndef RSA_H
#define RSA_H

#include "InfInt.h"

struct Key {
    InfInt n, e, d;
    InfInt p, q, dP, dQ, qInv;
};

Key generate_keys(int bits);
InfInt encrypt(InfInt message, Key key);
InfInt decrypt(InfInt ciphertext, Key key);
InfInt decrypt_crt(InfInt ciphertext, Key key);

#endif // RSA_H
