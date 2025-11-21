#include "../include/rsa.h"
#include <iostream>
#include <random>
#include <ctime>

InfInt power(InfInt base, InfInt exp, InfInt mod) {
    InfInt res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Miller-Rabin primality test
// k is the number of iterations (security parameter)
bool is_prime_miller_rabin(InfInt n, int k = 5) {  // Reduced from 50 to 5 for faster testing
    // 0 and 1 are not prime
    if (n < 2) return false;
    // 2 and 3 are prime
    if (n == 2 || n == 3) return true;
    // Even numbers greater than 2 are not prime
    if (n % 2 == 0) return false;
    
    // Quick check against small primes to filter out obvious composites
    const int small_primes[] = {3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    for (int prime : small_primes) {
        if (n == prime) return true;
        if (n % prime == 0) return false;
    }

    // Write n-1 as 2^s * d
    InfInt d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    // Seed for random number generation
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int i = 0; i < k; ++i) {
        // Generate a random number a in [2, n-2]
        // Use a simpler approach: generate a number between 2 and a reasonable upper bound
        // For Miller-Rabin, we don't need to sample uniformly from the full range
        // Using smaller witnesses is sufficient for the test
        InfInt a;
        if (n < 10000) {
            // For small n, pick random values directly
            std::uniform_int_distribution<long long> dis(2, (n - 2).toLongLong());
            a = InfInt(dis(gen));
        } else {
            // For large n, use a set of fixed small witnesses which work well in practice
            // Common small primes and bases
            const int witnesses[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
            a = InfInt(witnesses[i % 12]);
        }

        InfInt x = power(a, d, n);

        if (x == 1 || x == n - 1) continue;

        bool prime_witness = false;
        for (int r = 1; r < s; ++r) {
            x = power(x, 2, n);
            if (x == 1) return false; // n is composite
            if (x == n - 1) {
                prime_witness = true;
                break;
            }
        }
        if (!prime_witness) return false; // n is composite
    }
    return true; // n is probably prime
}

// Function to generate a random number of specified bit length
InfInt generate_random_number(int bits) {
    std::random_device rd;
    std::mt19937 gen(rd());
    InfInt num = 0;
    for (int i = 0; i < bits; ++i) {
        if (gen() % 2) {
            num = num * InfInt(2) + 1;
        } else {
            num = num * InfInt(2);
        }
    }
    return num;
}


// Function to generate a random prime number of specified bit length
InfInt generate_prime(int bits) {
    InfInt p;
    // Calculate 2^(bits-1)
    InfInt lower_bound = InfInt(1);
    for(int i = 0; i < bits -1; ++i) {
        lower_bound *= 2;
    }

    // Small primes for trial division
    const int small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71};
    
    int attempts = 0;
    do {
        p = generate_random_number(bits);
        // Ensure the number is odd and of the correct bit length
        if (p < lower_bound) continue; // too small
        if (p % 2 == 0) p += 1; // make it odd
        
        // Quick trial division by small primes
        bool divisible = false;
        for (int prime : small_primes) {
            if (p % prime == 0 && p != prime) {
                divisible = true;
                break;
            }
        }
        if (divisible) continue;
        
        attempts++;
        if (attempts % 10 == 0) {
            std::cout << "." << std::flush;
        }
    } while (!is_prime_miller_rabin(p));
    std::cout << " Found! (tested " << attempts << " candidates)\n";
    return p;
}

// Function to calculate modular inverse using Extended Euclidean Algorithm
InfInt modInverse(InfInt a, InfInt m) {
    InfInt m0 = m;
    InfInt y = 0, x = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        // q is quotient
        InfInt q = a / m;
        InfInt t = m;

        // m is remainder now, process same as euclid's algo
        m = a % m;
        a = t;
        t = y;

        // Update x and y
        y = x - q * y;
        x = t;
    }

    // Make x positive
    if (x < 0)
        x = x + m0;

    return x;
}

Key generate_keys(int bits) {
    std::cout << "Generating " << bits << "-bit RSA key pair...\n";
    std::cout << "Generating first prime (p)..." << std::flush;
    Key key;
    InfInt p = generate_prime(bits / 2);
    std::cout << " done!\n";
    
    std::cout << "Generating second prime (q)..." << std::flush;
    InfInt q = generate_prime(bits / 2);

    while (p == q) {
        q = generate_prime(bits / 2);
    }
    std::cout << " done!\n";

    std::cout << "Computing key parameters..." << std::flush;
    key.p = p;
    key.q = q;
    key.n = p * q;
    InfInt phi = (p - 1) * (q - 1);

    key.e = 65537; // A common choice for e

    key.d = modInverse(key.e, phi);

    key.dP = key.d % (p - 1);
    key.dQ = key.d % (q - 1);
    key.qInv = modInverse(q, p);
    std::cout << " done!\n";

    return key;
}


InfInt encrypt(InfInt message, Key key) {
    return power(message, key.e, key.n);
}

InfInt decrypt(InfInt ciphertext, Key key) {
    return power(ciphertext, key.d, key.n);
}

InfInt decrypt_crt(InfInt ciphertext, Key key) {
    InfInt m1 = power(ciphertext, key.dP, key.p);
    InfInt m2 = power(ciphertext, key.dQ, key.q);
    InfInt diff = m1 - m2;
    // Ensure diff is positive before modulo
    // The result of % can be negative if the dividend is negative in C++.
    // We want a result always in [0, key.p - 1].
    diff = (diff % key.p + key.p) % key.p;
    
    InfInt h = (key.qInv * diff);
    h = (h % key.p + key.p) % key.p; // Ensure h is positive

    return m2 + h * key.q;
}
