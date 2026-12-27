#include <iostream>
#include <string>

// --- ANSI color helpers ---
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define UNDER   "\033[4m"

// Foreground
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Background
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"

std::string InvalidInMsg = "\nPls Enter The Right Arguments\n";

void VALUEERROR(std::string err){
  std::cout << RED << "\nValue Error: " << RESET << err << std::endl;
}

void INVALIDINPUT(std::string err){
  std::cout << YELLOW << "\nInvalid Error: " << RESET << err << std::endl;
}
void GREENMSG(std::string msg){
  std::cout << std::endl << GREEN << msg << RESET << std::endl;
}
void REDMSG(std::string msg){
  std::cout << std::endl << RED << msg << RESET << std::endl;
}

void YELLOWMSG(std::string msg){
  std::cout << std::endl << YELLOW << msg << RESET << std::endl;
}

void BLUEMSG(std::string msg){
  std::cout << std::endl << BLUE << msg << RESET << std::endl;
}

void WHITEMSG(std::string msg){
  std::cout << std::endl << WHITE << msg << RESET << std::endl;
}
