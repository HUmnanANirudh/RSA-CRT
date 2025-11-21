#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "../include/rsa.h"

void print_help() {
    std::cout << "Usage: rsa-crt [option] [arguments...]\n";
    std::cout << "Options:\n";
    std::cout << "  -g, --generate <pub_key_file> <priv_key_file>  Generate a new key pair.\n";
    std::cout << "  -e, --encrypt <pub_key_file> <input_file> <output_file>   Encrypt a message.\n";
    std::cout << "  -d, --decrypt <priv_key_file> <input_file> <output_file>  Decrypt a message (standard).\n";
    std::cout << "  -dct, --decrypt-crt <priv_key_file> <input_file> <output_file> Decrypt a message (CRT optimized).\n";
    std::cout << "  -h, --help                                     Show this help message.\n";
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_help();
        return 1;
    }

    std::string option = argv[1];

    if (option == "-g" || option == "--generate") {
        if (argc != 4) {
            print_help();
            return 1;
        }
        Key key = generate_keys(2048);
        
        std::ofstream pub_file(argv[2]);
        pub_file << key.n << "\n";
        pub_file << key.e << "\n";
        pub_file.close();

        std::ofstream priv_file(argv[3]);
        priv_file << key.n << "\n";
        priv_file << key.d << "\n";
        priv_file << key.p << "\n";
        priv_file << key.q << "\n";
        priv_file << key.dP << "\n";
        priv_file << key.dQ << "\n";
        priv_file << key.qInv << "\n";
        priv_file.close();
        
        std::cout << "Keys generated successfully.\n";

    } else if (option == "-e" || option == "--encrypt") {
        if (argc != 5) {
            print_help();
            return 1;
        }
        Key key;
        std::ifstream pub_file(argv[2]);
        pub_file >> key.n >> key.e;
        pub_file.close();
        
        std::ifstream input_file(argv[3]);
        std::string message_str((std::istreambuf_iterator<char>(input_file)), std::istreambuf_iterator<char>());
        input_file.close();

        InfInt message(message_str);
        InfInt ciphertext = encrypt(message, key);

        std::ofstream output_file(argv[4]);
        output_file << ciphertext;
        output_file.close();

        std::cout << "Message encrypted successfully.\n";

    } else if (option == "-d" || option == "--decrypt") {
        if (argc != 5) {
            print_help();
            return 1;
        }
        Key key;
        std::ifstream priv_file(argv[2]);
        priv_file >> key.n >> key.d >> key.p >> key.q >> key.dP >> key.dQ >> key.qInv;
        priv_file.close();
        
        std::ifstream input_file(argv[3]);
        InfInt ciphertext;
        input_file >> ciphertext;
        input_file.close();

        InfInt decrypted_message = decrypt(ciphertext, key);
        
        std::ofstream output_file(argv[4]);
        output_file << decrypted_message;
        output_file.close();

        std::cout << "Message decrypted successfully.\n";

    } else if (option == "-dct" || option == "--decrypt-crt") {
        if (argc != 5) {
            print_help();
            return 1;
        }
        Key key;
        std::ifstream priv_file(argv[2]);
        priv_file >> key.n >> key.d >> key.p >> key.q >> key.dP >> key.dQ >> key.qInv;
        priv_file.close();
        
        std::ifstream input_file(argv[3]);
        InfInt ciphertext;
        input_file >> ciphertext;
        input_file.close();

        InfInt decrypted_message = decrypt_crt(ciphertext, key);
        
        std::ofstream output_file(argv[4]);
        output_file << decrypted_message;
        output_file.close();

        std::cout << "Message decrypted successfully using CRT.\n";

    } else if (option == "-h" || option == "--help") {
        print_help();
    } else {
        std::cout << "Invalid option.\n";
        print_help();
        return 1;
    }

    return 0;
}
