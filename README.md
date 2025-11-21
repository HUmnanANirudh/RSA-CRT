# RSA Cryptosystem with CRT Optimized Decryption

This project is a C++ implementation of the RSA cryptosystem, featuring an optimized decryption process using the Chinese Remainder Theorem (CRT).

## Features

- **RSA Key Generation**: Generates public and private key pairs of a specified bit length.
- **Standard Encryption**: Encrypts messages using the RSA algorithm.
- **Standard and CRT Decryption**: Decrypts messages using both the standard RSA algorithm and a faster CRT-optimized method.
- **Command-Line Interface**: Provides a simple CLI for key generation, encryption, and decryption.
- **Large Number Arithmetic**: Utilizes the `InfInt` header-only library for handling the large integers required in RSA.

## Prerequisites

- A C++ compiler that supports C++11 (e.g., `g++`).
- `make` for easy compilation.

## Building the Project

To build the project, simply run the `make` command in the root directory:

```bash
make
```

This will compile the source files and create an executable named `rsa-crt`.

## Usage

The application provides a command-line interface for key generation, encryption, and decryption.

### Key Generation

To generate a new key pair (e.g., 2048 bits) and save them to files:

```bash
./rsa-crt -g <public_key_file> <private_key_file> [bits]
```
* `<public_key_file>`: File to save the public key (n and e).
* `<private_key_file>`: File to save the private key (n, d, p, q, dP, dQ, qInv).

### Encryption

To encrypt a message from a file:

```bash
./rsa-crt -e <public_key_file> <input_file> <output_file>
```
* `<public_key_file>`: File containing the public key.
* `<input_file>`: File containing the message to be encrypted.
* `<output_file>`: File to save the encrypted ciphertext.

### Decryption (Standard)

To decrypt a ciphertext from a file using the standard RSA algorithm:

```bash
./rsa-crt -d <private_key_file> <input_file> <output_file>
```
* `<private_key_file>`: File containing the private key.
* `<input_file>`: File containing the ciphertext to be decrypted.
* `<output_file>`: File to save the decrypted message.

### Decryption (CRT Optimized)

To decrypt a ciphertext from a file using the CRT optimized RSA algorithm:

```bash
./rsa-crt -dct <private_key_file> <input_file> <output_file>
```
* `<private_key_file>`: File containing the private key.
* `<input_file>`: File containing the ciphertext to be decrypted.
* `<output_file>`: File to save the decrypted message.
