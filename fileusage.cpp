#include <iostream>
#include <vector>
#include <filesystem>

#include "tools.hpp"
#include "file.hpp"

using namespace std;
using namespace std::filesystem;

int main(int argc, char* argv[]) {
    // Set the output format to use the system's default locale
    std::cout.imbue(std::locale(""));

    // Check if the help switch is present and display help information if so
    switch_help(argc, argv);

    // Check if the regular expression switch is present
    bool x{ check_switch('x', argc, argv) };

    // Set the path to the current working directory by default
    path p{ current_path() };

    // Vector to store file information
    vector<file> files;

    // Iterate through command line arguments to find the directory path
    for (size_t i = 1; i < argc; i++) {
        if (argv[i][0] != '-' && argv[i][0] != '\\') {
            p = argv[i];
        }
    }

    // Scan the directory for files and populate the files vector
    scan(p, files, x, extract_regex(argc, argv, x));

    // Sort and reverse the files vector based on switches
    on_switch(files, check_switch('s', argc, argv), check_switch('r', argc, argv));

    // Format and display the file information
    format_file(files);

    return 0;
}