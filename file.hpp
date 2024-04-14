#pragma once            // Include guard to ensure header is included only once
#include <filesystem>   // Include the filesystem library for directory operations
#include <vector>       // Include the vector library for using vectors
#include <regex>        // Include the regex library for regular expressions

using namespace std;           // Using std namespace for convenience
using namespace std::filesystem;// Using filesystem namespace for filesystem operations

// Structure to represent a file with its size, count, and extension
struct file
{
    uintmax_t size{ 0 };        // Size of the file
    long long num{ 0 };         // Number of files with the same extension
    string extension;           // Extension of the file
};

// Function to extract regex pattern from command line arguments
string extract_regex(int argc, char* argv[], bool x);

// Function to scan a directory recursively and collect file information
void scan(const path& p, vector<file>& v, bool X, string ptrn);
