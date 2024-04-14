#include<cstring>
#include<iomanip>
#include<iostream>
#include <algorithm>
#include <vector>

#include "tools.hpp"
#include "file.hpp"

using namespace std;

// Function to sort and reverse the vector based on size or extension
void on_switch(vector<file>& v, bool s, bool r) {
    if (s) // If sort flag is true, sort by size
        sort(v.begin(), v.end(), [](const file f1, const file f2) {
        return f1.size < f2.size;
            });
    else // Otherwise, sort by extension
        sort(v.begin(), v.end(), [](const file f1, const file f2) {
        return f1.extension < f2.extension;
            });

    // If reverse flag is true, reverse the vector
    if (r)
        reverse(v.begin(), v.end());
}

// Function to check if a specific switch is present in the command line arguments
bool check_switch(char c, int argc, char* argv[]) {
    for (int i = 0; i < argc; i++) {
        if (argv[i][0] == '-' && (argv[i][1] == c || argv[i][2] == c)) return true;
    }
    return false;
}

// Function to display help information if help switch is present
void switch_help(int argc, char* argv[]) {
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            cout << "fileusage {v1.0.0} (c) 2024, Rahul\n" << endl;
            cout << "\tUsage: fileusage [--help] [-hrs(x regularexpression)] [folder]" << endl;
            cout << "\tswitches:" << endl;
            cout << "\t\th\thelp" << endl;
            cout << "\t\tr\treverse the order of the listing" << endl;
            cout << "\t\ts\tsort by file sizes" << endl;
            cout << "\t\tx\tfilter with a regular expression\n" << endl;
            cout << "\tfolder" << endl;
            cout << "\t\tstarting folder or current folder if not provided" << endl;
            exit(EXIT_SUCCESS); // Exit the program after displaying help information
        }
    }
}

// Function to format and display file information
void format_file(const vector<file>& v) {
    // Calculate the maximum width required for each column
    unsigned long long max_ext{ 3 }, max_num{ 3 }, max_size{ 3 };
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].extension.size() > max_ext) max_ext = v[i].extension.size();
        if (to_string(v[i].num).size() > max_num) max_num = to_string(v[i].num).size();
        if (to_string(v[i].size).size() > max_size) max_size = to_string(v[i].size).size();
    }

    // Calculate the total number of extensions, files, and total size
    unsigned long long total_ext{ v.size() }, total_files{ 0 }, total_size{ 0 };

    // Print the header for the table
    cout << right << setw(max_ext) << "Ext" << right << setw(max_num + 11) << "#" << right << setw(max_size + 11) << "Total" << endl;
    for (int i = 0; i < (max_ext + max_num + 10 + max_size + 10 + 3); i++) {
        cout << "-";
        if (i == (max_ext + max_num + 10 + max_size + 10 + 3 + -1)) cout << "\n";
    }

    // Print each file's information
    for (int i = 0; i < v.size(); i++) {
        total_files += v[i].num;
        total_size += v[i].size;
        cout << right << setw(max_ext) << v[i].extension <<"|" << right << setw(max_num + 10) << v[i].num << "|" << right << setw(max_size + 10) << v[i].size << endl;
        for (int i = 0; i < (max_ext + max_num + 10 + max_size + 10 + 3); i++) {
            cout << "-";
            if (i == (max_ext + max_num + 10 + max_size + 10 + 3 + - 1)) cout << "\n";
        }
    }

    // Print the total line
    cout<<"TOTAL ~" << right << setw(max_ext - 7) << total_ext << right << setw(max_num + 11) << total_files << " " << right << setw(max_size + 10) << total_size << endl;
}
