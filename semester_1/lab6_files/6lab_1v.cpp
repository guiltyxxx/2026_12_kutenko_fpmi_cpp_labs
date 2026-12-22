#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <iomanip>

std::string function(std::string s, std::string del){
     std::string  word, delimeter, first, last;
     std::vector<std::string> words, delimeters;

     bool isWord = false;

     for(int i = 0; i < s.size(); i++) {
          if(del.find(s[i]) == std::string::npos){
               if(!delimeter.empty()) {
                    if(!isWord){
                         first = delimeter;
                    }
                    else {
                         delimeters.push_back(delimeter);
                    }
                    delimeter.clear();
               }
               word += s[i];
          }
          else { if(!word.empty()) {
               words.push_back(word);
               word.clear(); 
               isWord = true;
               }
          delimeter += s[i];
          }
     }

     if(!word.empty()) {
          words.push_back(word);
     }

     if(!delimeter.empty()){
          if(!isWord) {
               first = delimeter;
          }
          else {
               last = delimeter;     
          }
     }


     std::string result = "";
     result += first;

     int j = 0;

     for(int i = static_cast<int>(words.size()) - 1; i >= 0; i--)  {
          result += words[i];

          if(j < delimeters.size()) {
               result += delimeters[j];
               j++;
          }
     }

     result += last;

     return result;
}

void writeLog(std::ofstream& log, std::string message) {
    std::time_t now = std::time(nullptr);
    std::tm* time = std::localtime(&now);

    log << std::put_time(time, "%d.%m.%Y %H:%M:%S")
        << " | " << message << '\n';
}


int main() {
     setlocale(LC_ALL, "Russian");

     std::ifstream fin("input.txt");
     std::ofstream fout("output.txt");
     std::ofstream log("log.txt");

     if (!log.is_open()) {
          std::cout << "Log file opening error";
          return 1;
     }

     writeLog(log, "opening file \"input.txt\"");

     if (!fin.is_open()) {
          writeLog(log, "file \"input.txt\" opening error");
          return 1;
     }

     writeLog(log, "file \"input.txt\" has been opened successfully");

     writeLog(log, "opening file \"output.txt\"");

     if (!fout.is_open()) {
          writeLog(log, "file \"output.txt\" opening error");
          return 1;
     }

     writeLog(log, "file \"output.txt\" has been opened successfully");

     std::string line;
     std::string del;

     std::cout << "Enter delimiters: ";
     std::getline(std::cin, del);

     writeLog(log, "delimiters have been entered");

     writeLog(log, "reading lines from \"input.txt\"");

     while (std::getline(fin, line)) {
          writeLog(log, "got line: \"" + line + "\"");

          std::string result = function(line, del);

          writeLog(log, "result: \"" + result + "\"");

          fout << result << '\n';

          writeLog(log, "result written to output.txt");
     }
     if (fin.bad()) {
          writeLog(log, "error while reading input.txt");
     }

     fin.close();
     fout.close();

     writeLog(log, "input.txt and output.txt have been closed");
     writeLog(log, "program has ended with code 0");

     log.close();

     return 0;

}

