// compile with this command:g++ main.cpp -lssl -lcrypto -lz -o mygit
// links the correct header file for the z-lib and openSSL
#include "headers/zstr.hpp"
#include <openssl/sha.h>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

// converts the hash data into an SHA1 code
std::string sha1(const std::string &input)
{
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char *>(input.data()), input.size(), hash);

    std::stringstream ss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    return ss.str();
}

int main(int argc, char *argv[])
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here!\n";

    // TODO: Uncomment the code below to pass the first stage
    if (argc < 2)
    {
        std::cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }

    std::string command = argv[1];

    if (command == "init")
    {
        try
        {
            std::filesystem::create_directory(".git");
            std::filesystem::create_directory(".git/objects");
            std::filesystem::create_directory(".git/refs");

            std::ofstream headFile(".git/HEAD");
            if (headFile.is_open())
            {
                headFile << "ref: refs/heads/main\n";
                headFile.close();
            }
            else
            {
                std::cerr << "Failed to create .git/HEAD file.\n";
                return EXIT_FAILURE;
            }

            std::cout << "Initialized git directory\n";
        }
        catch (const std::filesystem::filesystem_error &e)
        {
            std::cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }
    }
    else if (command == "cat-file")
    {
        if (argc <= 3)
        {
            std::cerr << "Invalid arguments, required `-p <blob-sha>`\n";
            return EXIT_FAILURE;
        }
        const std::string flag = argv[2];
        if (flag != "-p")
        {
            std::cerr << "Invalid flag for cat-file, expected `-p`\n";
            return EXIT_FAILURE;
        }

        const std::string hash = argv[3];
        const std::string dir_name = hash.substr(0, 2);
        const std::string blob_sha = hash.substr(2);

        std::string path = ".git/objects/" + dir_name + "/" + blob_sha;
        zstr::ifstream com(path, std::ofstream::binary);

        if (!com.is_open())
        {
            std::cerr << "Failed to open the object file.\n";
            return EXIT_FAILURE;
        }
        std::string obj_content{std::istreambuf_iterator<char>(com), std::istreambuf_iterator<char>()};
        com.close();

        const auto disp_content = obj_content.substr(obj_content.find('\0') + 1);
        std::cout << disp_content << std::flush;
    }
    else if (command == "hash-object")
    {
        // Checking if user command is correct or not
        if (argc < 4)
        {
            std::cerr << "Invalid arguments, required `-w <file-name>`\n";
            return EXIT_FAILURE;
        }

        std::string flag = argv[2];
        if (flag != "-w")
        {
            std::cerr << "Invalid flag for file-name, expected `-w`\n";
            return EXIT_FAILURE;
        }

        // extracting file path and storing it's data
        auto hash_file_path = std::filesystem::path(std::string(argv[3]));
        auto hash_file = std::ifstream(hash_file_path, std::ios::binary);
        const std::string data = std::string(std::istreambuf_iterator<char>(hash_file), std::istreambuf_iterator<char>());

        // formatting the data, creating and displaying the SHA1 code;
        const std::string formatted_data = "blob " + std::to_string(data.size()) + '\0' + data;
        const std::string hash = sha1(formatted_data);
        std::cout << hash << std::endl;

        // compressing the formatted data
        uLongf compressed_size = compressBound(formatted_data.size());
        std::string compressed;
        compressed.resize(compressed_size);

        compress(reinterpret_cast<Bytef *>(&compressed[0]), &compressed_size, reinterpret_cast<const Bytef *>(formatted_data.data()), formatted_data.size());
        compressed.resize(compressed_size);

        // creating the objects folder
        std::filesystem::path dirc = std::filesystem::path(".git") / "objects" / hash.substr(0, 2);
        std::filesystem::create_directories(dirc);

        // creating the objects file
        std::filesystem::path obj_file_path = dirc / hash.substr(2);

        // creating the object file and writing the compressed data into it
        std::ofstream obj_file(obj_file_path, std::ios::binary);
        obj_file << compressed;
    }
    else
    {
        std::cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
