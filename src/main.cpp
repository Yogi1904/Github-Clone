#include "headers/zstr.hpp"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

int main(int argc, char *argv[])
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here!\n";

    // TODO: Uncomment the code below to pass the first stage

    if (argc < 2) {
        std::cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }
    
    std::string command = argv[1];
    
    if (command == "init") {
        try {
            std::filesystem::create_directory(".git");
            std::filesystem::create_directory(".git/objects");
            std::filesystem::create_directory(".git/refs");
    
            std::ofstream headFile(".git/HEAD");
            if (headFile.is_open()) {
                headFile << "ref: refs/heads/main\n";
                headFile.close();
            } else {
                std::cerr << "Failed to create .git/HEAD file.\n";
                return EXIT_FAILURE;
            }
    
            std::cout << "Initialized git directory\n";
        } catch (const std::filesystem::filesystem_error& e) {
            std::cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }
    } 
    else if(command == "cat-file"){
        if (argc <= 3) {
        std::cerr << "Invalid arguments, required `-p <blob-sha>`\n";
        return EXIT_FAILURE;
        }
        const std::string flag = argv[2];
        if (flag != "-p") {
        std::cerr << "Invalid flag for cat-file, expected `-p`\n";
        return EXIT_FAILURE;
        }

        const std::string hash = argv[3];
        const std::string dir_name = hash.substr(0,2);
        const std::string blob_sha = hash.substr(2);

        std::string path = ".git/objects/" + dir_name + "/" + blob_sha;
        zstr::ifstream com(path, std::ofstream::binary);

        if(!com.is_open()){
            std::cerr << "Failed to open the object file.\n";
            return EXIT_FAILURE;
        }
        std::string obj_content{std::istreambuf_iterator<char>(com), std::istreambuf_iterator<char>()};
        com.close();
        
        const auto disp_content = obj_content.substr(obj_content.find('\0')+1) + " Content Approved";
        std::cerr << disp_content << std::flush;
    }
    else {
        std::cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
