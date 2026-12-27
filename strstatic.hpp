#pragma once

#include <iostream>
#include <string>
#include <cctype>
using std::string;

class StringOperation
{
public:

    static char to_upper(char c){
        if (c >= 'a' && c <= 'z'){
            c -= 32;
            return c;
        }

        return c;
    }


    static char to_lower(char c){
        if(c>='A' && c <= 'Z'){
            c += 32;
            return c;
        }

        return c;
    }


    static char toggle(char c){
        if (c >= 'a' && c <= 'z'){
            return to_upper(c);

        }else if(c>='A' && c <= 'Z'){
            return to_lower(c);
        }

        return c;
    }


    static string remove_spaces(string& str){
        if (str.length()>0){
            for (size_t i =0;i<str.length();){
                if (str[i] == ' '){
                    str.erase(i,1);

                }else i++;
            }
        }
        return str;
    }
    static string string_upper(const string& str){
      string result = "";
      if (str.length() >0){
          for (char c:str){
              result += to_upper(c);
          }
      }
      return result;
    }
    static void string_lower(string& str){
      string result = "";
      if (str.length() >0){
          for (char c:str){
              result += to_lower(c);
          }
      }
      str = result;
    }

    static void toggle_string(string& str){
        string result ="";

        if (str.length() >0){
            for (char i:str){
                result += toggle(i);
            }
        }
        str = result;
    }


    static string reverse_string(const string str){
        string result = "";
        size_t size = str.length();

        if (size >0){
            for (int i=size-1;i>=0;i--){
                result += str[i];
            }
        }
        return result;
    }


    static int count_vowles(const string str){
        int vowles_count = 0;
        string vowles = "aoiueAOIUE";

        for (char c:str){
                if (vowles.find(c) != string::npos){
                    vowles_count++;
            }
        }
        return vowles_count;
    }


    static int count_words(const string str){
        int count_words = 0;
        bool change = false;

        for (size_t i=0;i<str.length();i++){
            if (isspace(str[i]) != 0){
                    change = false;

            }else if(!change){
                change=true;
                count_words++;
            }
        }
        return count_words;
    }
    static string remove_duplicate(string str) {
      for (size_t i = 0; i < str.size(); i++) {
        for (size_t j = i + 1; j < str.size(); j++) {
          if (str[i] == str[j] && std::isspace(str[j]) == 0) {
            str.erase(j, 1);
            j--;

          }
        }
      }
      return str;
    }


    static bool is_palindrome(const string str){
        return reverse_string(str) == str;
    }


    static int cont_char(const string str,const char c){
        int char_count = 0;

        for (char s:str){
            if (s == c) {char_count++;}
        }
        return char_count;
    }


    static string capit(string str){
        bool change = false;

        for (size_t i=0;i<str.length();i++){
            if (isspace(str[i]) != 0){change = false;}

            else if(!change){
                change=true;
                str[i] = (char)to_upper(str[i]);
            }
        }
        return str;
    }


    static void PrintStringInfo(const string str){
        std::cout << "Words: "<<count_words(str)<<"\n"<<"Vowles: "<<
        count_vowles(str)<<"\n"<<"Is Palindrome: "<<is_palindrome(str) << std::endl;
    }

//    static bool is_anagram(string strc,string strv){

//  }
};
