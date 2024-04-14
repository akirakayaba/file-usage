#include <stack>

#include "file.hpp"
#include "tools.hpp"

namespace fs = std::filesystem;

// Function to extract regex pattern from command line arguments
string extract_regex(int argc, char* argv[], bool x) {
    if (!x) return ""; // Return empty string if x flag is not set
    for (int i = 0; i < argc; i++) {
        // Check if the argument starts with '-x', '-xx', or '-xxx'
        if (argv[i][0] == '-' && (argv[i][1] == 'x' || argv[i][2] == 'x' || argv[i][3] == 'x')) {
            return argv[i + 1]; // Return the next argument as regex pattern
        }
    }
    return ""; // Return empty string if regex pattern not found
}

// Function to scan a directory recursively
void scan(const fs::path& p, vector<file>& v, bool X, string ptrn) {
    regex pattern(ptrn); // Compile the regex pattern
    try {
        for (const auto& entry : fs::recursive_directory_iterator(p, fs::directory_options::skip_permission_denied)) {
            if (!fs::is_directory(entry.path())) { // Check if entry is a file
                string ext = entry.path().extension().string(); // Get the file extension
                if (X && !regex_search(ext, pattern) && ptrn != "") continue; // Skip if extension does not match pattern
                bool found{ false };
                // Iterate over existing files in vector
                for (int i = 0; i < v.size(); i++) {
                    // If file extension matches, update size and count
                    if (v[i].extension == ext) {
                        v[i].size += fs::file_size(entry.path());
                        v[i].num++;
                        found = true;
                        break;
                    }
                }
                // If file extension not found, add new entry to vector
                if (!found) {
                    file f;
                    f.extension = ext;
                    f.size = fs::file_size(entry.path());
                    f.num = 1;
                    v.push_back(f);
                }
            }
        }
    }
    // Catch block to handle general exceptions
    catch (const std::exception& e) {
        // Print an error message indicating the directory that caused the error and the exception message
        std::cerr << "Error accessing directory: " << p << " - " << e.what() << std::endl;
    }
    // Catch block to handle filesystem-specific exceptions
    catch (const std::filesystem::filesystem_error& e) {
        // Print an error message with the exception message
        std::cerr << "Error accessing directory: " << e.what() << std::endl;
    }
}