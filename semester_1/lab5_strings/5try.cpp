#include <iostream>
#include <string>
#include <vector>


int main() {
     setlocale(LC_ALL, "Russian");

     std::string s, del, word, delimeter, first, last;
     std::vector<std::string> words, delimeters;
     std::cout << "Введи строку: ";
     std::getline(std::cin, s);

     std::cout << "Введи разделители";
     std::getline(std::cin, del);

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

     std::cout << first;

     int j = 0;

     for(int i = words.size()-1; i >= 0; i-- ) {
          std::cout << words[i];

          if(j < delimeters.size()) {
               std::cout << delimeters[j];
               j++;
          }
     }

     std::cout << last;
     
     return 0;

}

