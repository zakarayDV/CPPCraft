#include <cstdio>
#include <ios>
#include <thread>
#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <stdint.h>
#include <algorithm>
#include <tuple>
#include <vector>
#include <limits>
#include <map>

#include "LogErr&Colors.hpp"
#include "strstatic.hpp"
#include "ref_math.hpp"

using std::string;
using so = StringOperation;

enum Tools{
  hand,wood_pix,stone_pix,iron_pix,dimends_pix// 0 1 2 3 4
// 0     1        2         3       4
};
enum Sowrds{
  hand_s,wood_s,stone_s,iron_s,dim_s
};

struct goods{
  float y,x;
};

struct Matirail{
  int32_t stick=0;
  int32_t wood=0;
  int32_t dirt=0;
  int32_t stone=0;
  int32_t coal=0;
  int32_t iron=0;
  int32_t dim=0;
};
struct Smilted_Matir{
  int32_t iron = 0;
  int32_t dim = 0;
  // its ganna be more ores
};

struct Upgrade{
  int8_t pix_capacity = 1;
  int16_t inv_size = 40;
};
struct UpgradeCost{
  int16_t pix_capacity = 6;
  int16_t inv_size = 35;
  int16_t hand_dmg = 10;
  int16_t wood_s = 15;
  int16_t stone_s = 25;
  int16_t iron_s = 35;
  int16_t dim_s = 60;
};

struct Sowrddata{
  string name;
  double dmg;
  int drubbility;
  int value = 0;
};

struct Player{
  double dmg = 1;
  float dripability = 0;
  double health = 200;
  int16_t points = 0;
  double diffence = 0.8;
};

struct Enemy{
  double health = 0;
  double dmg = 0;
  double diffence = 0;
  int16_t giv_points = 0;
};


void calc(std::vector<Tools>& inv_tools,int& num);
void upgradsys(Upgrade& upgrade,int16_t& pointes,Player& player,UpgradeCost& upgrade_cost);
void craftsys(Smilted_Matir& sml_matir,Matirail& matir,std::vector<Tools>& inv_tools,std::vector<Sowrds>& inv_swords,int32_t& sum);
void fightsys(Player& player,Enemy& enemy,std::map<string,Sowrddata>& sowrd_character,std::vector<Sowrds>& inv_sowrds);
void diffuclty(Enemy& enemy);
void waepon(std::vector<Sowrds>& inv_sowrds,Player& player,std::map<string,Sowrddata>& sowrd_character);
void restor_values(Player& player,Enemy& enemy);
void show_sowred(std::vector<Sowrds>& inv_sowrds);
void max_farm(int32_t& current_matir,const Upgrade upgrade);
void fernc(Matirail& matir, Smilted_Matir& sml_matir);
void show_smlt_ore(Smilted_Matir sml_matir);
void smlt_this(Matirail& matir,int32_t& sml_matir,std::chrono::duration<float>& time,const std::chrono::duration<float> ore_per_sec);
void tutorial();



int main(){
  // Sowrds sowrds;
  Enemy enemy;
  Player player;
  Upgrade upgrade;
  Matirail matir;
  UpgradeCost upgrade_cost;
  string mode;
  string toolsmsg = "\nYou Do Not Have The Right Tool!!\n";
  Smilted_Matir sml_matir;
  int32_t sum = 0;
  int over_size = 0;

  std::map<string,Sowrddata> sowrd_character{{"1",{.name = "hand", .dmg = 3, .drubbility = 0, .value = 0}},
    {"2",{.name = "wood sowrd", .dmg = 8, .drubbility = 1, .value = 1}},
    {"3",{.name = "stone sowrd", .dmg = 15, .drubbility = 2, .value = 2}},
    {"4",{.name = "iron sowrd", .dmg = 25, .drubbility = 5, .value = 3}},
    {"5",{.name = "dimend sowrd", .dmg = 40, .drubbility = 6, .value = 4}}};

  std::vector<int32_t*> inv_matir{&matir.stick,&matir.wood,&matir.dirt,&matir.coal,&matir.stone,&matir.iron,&matir.dim};
  std::vector<string> matir_names{"== Stick","== Wood","== Dirt","== Coal","== Stone","== Iron","== Dimends"};
  std::vector<Tools> inv_tools{hand};
  std::vector<string> tools_name{"Hand","Wood Pickaxe","Stone Pickaxe","Iron Pickaxe","Dimends Pickaxe"};
  std::vector<Sowrds> inv_sowrds{hand_s};

  GREENMSG("\n\nWelcom To CPPCRAFT Game!!\n");
  tutorial();

  std::cout << so::capit("== Ruls:\n"
    "=== [1]do not prees spaces between the words exepte in craft/upgrade section!!\n"
    "=== [2]writh in just lower cases!!\n"
    "=== [3]if you dont you coocked or ur pc ha ha ha!!\n\n");

  while(true){
    std::cout << "Start: ";
    getline(std::cin,mode);
    string mod = so::remove_spaces(mode);
    if (mod == "q"){
      break;
    }else if (mod == "tools"){
      for (size_t i=0;i < inv_tools.size();i++){
        std::cout << tools_name[i] << std::endl;
      }
    }else if (mod == "rc"){
      for (size_t i=0;i < inv_matir.size();i++){
        std::cout << matir_names[i] << ": " << *inv_matir[i] << std::endl;
      }
    }else if(mod == "wood"){
      max_farm(matir.wood,upgrade);

    }else if(mod == "stone"){
      if (sum >= 1)
        max_farm(matir.stone,upgrade);
      else{REDMSG(toolsmsg);}

    }else if(mod == "coal"){
      if (sum >= 1)
        max_farm(matir.coal,upgrade);
      else{REDMSG(toolsmsg);}

    }else if(mod == "iron"){
      if (sum >= 3)
        max_farm(matir.iron,upgrade);
      else{REDMSG(toolsmsg);}

    }else if(mod == "dimends"){
      if (sum >= 6)
        max_farm(matir.dim,upgrade);
      else{REDMSG(toolsmsg);}

    }else if (mod == "craft"){
      craftsys(sml_matir,matir,inv_tools,inv_sowrds,sum);
    }else if (mod == "up"){
      upgradsys(upgrade,player.points,player,upgrade_cost);
    }else if (mod == "fight"){
      fightsys(player,enemy,sowrd_character,inv_sowrds);
    }else if (mod == "wp"){
      show_sowred(inv_sowrds);
    }else if (mod == "points"){
      std::cout << "\nPoints: " << player.points << "\n\n";
    }else if (mod == "sml_matir"){
      show_smlt_ore(sml_matir);
    }else if (mod == "help"){
      tutorial();
    }else if (mod == "smlt"){
      fernc(matir,sml_matir);
    }else if (mod == "hack"){
      upgrade.pix_capacity = 3;
      matir.dim = 40;
      matir.iron = 40;
      inv_sowrds.push_back(iron_s);
    }else{std::cout << "Invailed Input!! Type 'help'\n";}
  }
  return 0;
}

void calc(std::vector<Tools>& inv_tools,int& sum){
  for (size_t i=0;i<inv_tools.size();i++){
    sum += inv_tools[i];
  }
}


void fightsys(Player& player,Enemy& enemy,std::map<string,Sowrddata>& sowrd_character,std::vector<Sowrds>& inv_sowrds){
  restor_values(player,enemy);
  waepon(inv_sowrds,player,sowrd_character);
  diffuclty(enemy);
  double en_dmg_at_deffince = enemy.dmg;
  double pl_dmg_at_deffince = player.dmg;
  char choise;
  int enemy_reduce_mount = std::round((1 - enemy.diffence)*100);
  int player_reduce_mount= std::round((1 - player.diffence)*100);
  string mod;
  bool reducedmg = true;
  int rounds = 0;

  std::cout << "== [1]Run/[2]Fight: ";
  std::cin >> choise;

  switch (choise){
    case '1':std::cout << so::capit("====== you not ganna lose or win nothing!!\n");
      break;
    case '2':
      std::cout << "FIGHT!!!\n";
      while (player.health > 0 && enemy.health > 0){
        player.dripability -= 1;
        std::cout << "== 'hit' Or 'deffince' ==>Reduce Enemy Dmg By "<<  enemy_reduce_mount << "% And Yours By " << player_reduce_mount << "%: ";
        std::cin >> mod;
        rounds = 0;

        if (mod == "hit" || mod == "deffince"){
          std::cout << "How many rounds do you want to perform this action?: ";
          std::cin >> rounds;
        }else{std::cout << "invalid input\n";continue;}
        if (rounds <= 0){
          std::cout << "Most Be Positive!!\n";
        }else if (rounds > 0){
          while (rounds != 0 && enemy.health > 0 && player.health > 0){

            if (mod == "hit"){
              if (player.health > 0){
                enemy.health -= player.dmg;
                std::cout << "Enemy Bleeding!! \nEnemy Health: " << to_zero(enemy.health) << std::endl;
              }else{REDMSG("\nYou Dead!!\n\n");break;}
              if (enemy.health > 0){
                std::cout << "Enemy Turn!!!\n";
                player.health -= enemy.dmg;
                std::cout << "Player Bleeding!! \nPlayer Health: " << to_zero(player.health) << std::endl;
              }else{REDMSG("\nEnemy Dead!!\n\n");break;}
              rounds--;
            }else if (mod == "deffince"){
              if (reducedmg){
                en_dmg_at_deffince *= enemy.diffence;
                pl_dmg_at_deffince *= player.diffence;
            }
              reducedmg = false;
              if (player.health > 0){
                enemy.health -= pl_dmg_at_deffince;
                std::cout << "Enemy Bleeding!! \nEnemy Health: " << to_zero(enemy.health) << std::endl;
              }else{REDMSG("\nYou Dead!!\n\n");break;}
              if (enemy.health > 0){
                std::cout << "Enemy Turn!!!\n";
                player.health -= en_dmg_at_deffince;
                std::cout << "Player Bleeding!! \nPlayer Health: " << to_zero(player.health) << std::endl;
              }else {REDMSG("\nEnemy Dead!!\n\n");break;}
              rounds--;
            }
          }
        }else{
          std::cout << "Value Error!\n";exit(0);
        }
      }
      break;
    default: std::cout << "Invalid Input\n";break;
  }

  if (player.health > 0 && enemy.health <= 0){
    std::cout << "\n\n\033[38;2;0;255;0m====You Win!!\033[0m\n\n\n";
    player.points += enemy.giv_points;
  }else{
    std::cout << "\n\n\033[38;2;255;0;0mYou Lose!!\033[0m\n\n\n";
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}

void diffuclty(Enemy& enemy){
  char difficulty = 0;
  std::cout << so::capit("== choose a difficulty:\n=== [1]Potato{4points/enemy}\n=== [2]Eeasy{8points/enemy}\n=== [3]Normal{14points/enemy}\n"
  "=== [4]Hard{22pointes/enemy}\n=== [5]Hero{35points/enemy}\n=== [6]Hell{60points/enemy}\n");
  while (enemy.dmg== 0){
    std::cout << "Choose: ";
    std::cin >> difficulty;
    switch (difficulty){
      case '1':
        enemy.dmg = 10;
        enemy.health = 40;
        enemy.giv_points = 4;
        enemy.diffence = 0.1;// -90%
        break;
      case '2':
        enemy.dmg = 20;
        enemy.health = 100;
        enemy.giv_points = 8;
        enemy.diffence = 0.3;// 60%
        break;
      case '3':
        enemy.dmg = 30;
        enemy.health = 160;
        enemy.giv_points = 14;
        enemy.diffence = 0.4; // 40%
        break;
      case '4':
        enemy.dmg = 38;
        enemy.health = 300;
        enemy.giv_points = 22;
        enemy.diffence = 0.5; // 20%
        break;
      case '5':
        enemy.dmg = 60;
        enemy.health = 500;
        enemy.giv_points =35;
        enemy.diffence = 0.7; // 10%
        break;
      case '6':
        enemy.dmg = 90;
        enemy.health = 1000;
        enemy.giv_points = 60;
        enemy.diffence = 0.9;
        break;
      default: std::cout << so::capit("invalid input!!\n");break;
    }
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}

void waepon(std::vector<Sowrds>& inv_sowrds,Player& player,std::map<string,Sowrddata>& sowrd_character){
  string wepon;
  while (player.dmg == 0){
    std::cout << "= 1:hand/2:wood sowrd/3:stone sowrd/4:iron sowrd/5:dimend sowrd\n";
    std::cout << "==What Waepon You Ganna Use??: ";
    getline(std::cin,wepon);
    auto it = sowrd_character.find(wepon);
    if (it != sowrd_character.end()){
      if (std::find(inv_sowrds.begin(),inv_sowrds.end(),it->second.value) != inv_sowrds.end()){
        player.dmg = it->second.dmg;
        player.dripability = it->second.drubbility;

        break;
      }else {std::cout << "You Do Not Have This Sowrd!!\n";}
    }else{INVALIDINPUT("Choise A Number In Sowrds List Pls");}
  }
}

void upgradsys(Upgrade& upgrade,int16_t& pointes,Player& player,UpgradeCost& upgrade_cost){
  char upgoption;
  char whatsowrd;
  bool Uout = false;
  int up_pixcapacity = 1;
  float increes_mount = 1.6;

  if (pointes >0){
    std::cout << so::capit("== Uprade obtions:\n=== [1]Upgrade pix capacity\n=== [2]Upgrade inv size[") << upgrade.inv_size
    << "==>" << (upgrade.inv_size + 40) << "]\n[3]Upgrade sowrds\n[h]To see how much cost\n";
  }else{
    YELLOWMSG("You Do Not Have Any Pointes!!\n");
    Uout = true;
  }

  while (!Uout){
    std::cout << "== Upgrade: ";
    std::cin >> upgoption;
    switch (upgoption){
      case '1':
        if (player.points >= upgrade_cost.pix_capacity){
          upgrade.pix_capacity += up_pixcapacity;
          upgrade_cost.pix_capacity *= increes_mount;// up_cos.pix_cap is integer so its gonna remove the floating points
        }else{YELLOWMSG(so::capit("you do not have enogh points!!\n"));break;}
        break;
      case '2':
        if (player.points >= upgrade_cost.inv_size){
          upgrade.inv_size += 40;
          upgrade_cost.inv_size *= increes_mount;
          pointes -= upgrade_cost.inv_size;
        }else{YELLOWMSG(so::capit("you do not have enogh points!!\n"));break;}
        break;
      case '3':
        BLUEMSG("==[1]Wood Sowrd\n==[2]Stone Sowrd\n==[3]Iron Sowrd\n==[4]Dimends Sowrd\n");
        std::cin >> whatsowrd;
      case 'h':
        std::cout << so::capit("pix capacity ==> ") << upgrade_cost.pix_capacity << "\n"
          << so::capit("inv size ==> ")<< upgrade_cost.inv_size << "\n"
          << "Sowrds:\n== Wood Sowrd ==> " << upgrade_cost.wood_s << "\n"
          << "== Stone Sowrd ==> "  << upgrade_cost.stone_s << "\n"
          << "== Iron Sowrd ==> " << upgrade_cost.iron_s << "\n"
          << "== Dimend Sowrd ==> " << upgrade_cost.dim_s << "\n";
        break;

      case 'q':
        Uout = true;
        break;
    };
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
  }

}

void craftsys(Smilted_Matir& sml_matir,Matirail& matir,std::vector<Tools>& inv_tools,std::vector<Sowrds>& inv_sowrds,int32_t& sum){
  string rc_message = "you dont have recources!!\n";
  char craft;
  bool out = false;
  while (!out){
    std::cout << "== Craft Obtions:\n=== [0]Stick\n=== [1]Wood Pix\n=== [2]Stone Pix\n=== [3]Iron Pix\n=== [4]Dimends Pix\n"
    "=== [5]Wood Sowrd\n=== [6]Stone Sowrd\n=== [7]Iron Sowrd\n=== [8]Dimend Sowrd\n=== [h]Help\n"
    "=== Enter By Number[q:exit_craft_stastion]\n\n";
    std::cout << "Craft: ";
    std::cin >> craft;
    switch (craft){
      case '0'://Stick
        if (matir.wood >= 1){
          matir.stick += 1;
          matir.wood -= 1;
          GREENMSG("\nCrafted.\n\n");
          break;
        }else {std::cout << so::capit(rc_message);break;}
      case '1'://Wood Pix
        if (matir.stick >= 2 && matir.wood >= 3){
          if (std::find(inv_tools.begin(),inv_tools.end(),wood_pix/*tool value*/) == inv_tools.end()){
            matir.stick -= 2;
            matir.wood -= 3;
            inv_tools.push_back(wood_pix);
            calc(inv_tools,sum);
            GREENMSG("\nCrafted.\n\n");
            break;
          }else{std::cout << so::capit("you already have wood pix\n");break;}

        }else {std::cout << so::capit(rc_message);break;}
      case '2'://Stone Pix
        if (matir.stick >= 2 && matir.stone >=3){
          if (std::find(inv_tools.begin(),inv_tools.end(),stone_pix) == inv_tools.end()){
            matir.stick -= 2;
            matir.stone -= 3;
            inv_tools.push_back(stone_pix);
            calc(inv_tools,sum);
            GREENMSG("\nCrafted.\n\n");

            break;
          }else{std::cout << so::capit("you already have wood pix\n");break;}

        }else{std::cout << so::capit(rc_message);break;}
      case '3'://Iron dim
        if (matir.stick >= 2 && sml_matir.iron >= 3){
          if (std::find(inv_tools.begin(),inv_tools.end(),iron_pix) == inv_tools.end()){
            matir.stick -= 2;
            matir.iron -= 3;
            inv_tools.push_back(iron_pix);
            calc(inv_tools,sum);
            GREENMSG("\nCrafted.\n\n");
            break;
          }else{std::cout << so::capit("you already have wood pix\n");break;}

        }else{std::cout << so::capit(rc_message);break;}
      case '4':// Dim Pix
        if (matir.stick >= 2 && sml_matir.dim >= 3){
          if (std::find(inv_tools.begin(),inv_tools.end(),dimends_pix) == inv_tools.end()){
            matir.stick -= 2;
            matir.dim -= 3;
            inv_tools.push_back(dimends_pix);
            calc(inv_tools,sum);
            GREENMSG("\nCrafted.\n");
            break;
          }else{std::cout << so::capit("you already have wood pix\n");break;}

        }else{std::cout << so::capit(rc_message);break;}
      case '5'://wood sowrd
        if (matir.stick >= 1 && matir.wood >=2){
          inv_sowrds.push_back(wood_s);
          matir.stick -= 1;
          matir.wood -= 2;
          GREENMSG("\nCrafted\n");
        }else{std::cout << so::capit(rc_message);}
        break;
      case '6'://stone sowrd
        if (matir.stick >= 1 && matir.stone >=2){
          inv_sowrds.push_back(stone_s);
          matir.stick -= 1;
          matir.stone -= 2;
          GREENMSG("\nCrafted\n");
        }else{std::cout << so::capit(rc_message);}
        break;
      case '7'://iron sowrd
        if (matir.stick >= 1 && matir.iron >=2){
          inv_sowrds.push_back(iron_s);
          matir.stick -= 1;
          matir.iron -= 2;
          GREENMSG("\nCrafted\n");
        }else{std::cout << so::capit(rc_message);}
        break;
      case '8'://dim sowrd
        if (matir.stick >= 1 && matir.dim >=2){
          inv_sowrds.push_back(dim_s);
          matir.stick -= 1;
          matir.dim -= 2;
          GREENMSG("\nCrafted\n");
        }else{std::cout << so::capit(rc_message);}
        break;
      case 'h':
        std::cout << "\n\n[stick:==>1wood][wood/stone/iron/dim pix:==>{2stick/3woods/stones/irons/dims}]\n"
        "[wood/stone/iron/dim sowrd:==>{1stick/2woods....ect}]\n\n";
        break;
      case 'q':
        out = true;
    }
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}

void restor_values(Player& player,Enemy& enemy){
  player.dmg = 0;
  player.health = 200;
  player.diffence = 0.8;

  enemy.dmg = 0;
  enemy.health = 0;
  enemy.diffence = 0;
}

void show_sowred(std::vector<Sowrds>& inv_sowrds){

  for (size_t i=0;i<inv_sowrds.size();i++){
    int coise = inv_sowrds[i];
    switch (coise){
      case 0: std::cout<< "Hand"<< std::endl;break;
      case 1: std::cout<< "Wood Sowrd"<< std::endl;break;
      case 2: std::cout<< "Stone Sowrd"<< std::endl;break;
      case 3: std::cout<< "Iron Sowrd"<< std::endl;break;
      case 4: std::cout<< "Dimend Sowrd"<< std::endl;break;
    }
  }
}
void max_farm(int32_t& current_matir,const Upgrade upgrade){
  int matir_lefts = 0;
  if (current_matir < upgrade.inv_size){
    if (current_matir + upgrade.pix_capacity > 40){
      matir_lefts = upgrade.inv_size - current_matir;
      current_matir += matir_lefts;
    }else{current_matir += upgrade.pix_capacity;}
  }else {REDMSG(so::capit("\n\nInventory Full!!\n"));}
}

void fernc(Matirail& matir,Smilted_Matir& sml_matir){
  using namespace std::literals::chrono_literals;

  string choise;
  std::chrono::duration<float> time = 0s;
  std::chrono::duration<float> ore_per_sec;
  while (true){
    if (matir.coal <= 0 && matir.wood <= 0){
      YELLOWMSG("\n\nYou Do Not Have Any Coal Or Wood");
      break;
    }
    std::cout << "\nWhat Ore You Want To Smilt [dim][iron][q:exit]: ";
    std::cin >> choise;

    if (choise == "dim"){
      ore_per_sec = 3s;
      smlt_this(matir,sml_matir.dim,time,ore_per_sec);
    }else if (choise == "iron"){
      ore_per_sec = 1s;
      smlt_this(matir,sml_matir.dim,time,ore_per_sec);
    }else if (choise == "q"){
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
      break;
    }

  }

}

void smlt_this(Matirail& matir,int32_t& sml_matir,std::chrono::duration<float>& time,const std::chrono::duration<float> ore_per_sec){
  int ore = 0;
  string fuil_type;
  int fuil = 0;
  using namespace std::literals::chrono_literals;
  char ready;
  int32_t* current_ore = (ore_per_sec == 3s ? &matir.dim:&matir.iron);
  int32_t* current_fuil;


  while (true){
    if (*current_ore > 0){
      std::cout << "\n\nHow Many Ores You Want To Smilt [You Have: " << *current_ore << "]:";
      std::cin >> ore;

      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
      std::cout << so::capit("what do you want to use 'wood=> 1ore/1wood'|'coal => 4ores/1coal': ");
      getline(std::cin, fuil_type);
      so::string_lower(fuil_type);

      if (fuil_type == "wood"){
        fuil = ore;
        current_fuil = &matir.wood;
      }else if (fuil_type == "coal"){
        fuil = std::ceil(ore / 4);
        current_fuil = &matir.coal;
      }else{INVALIDINPUT(InvalidInMsg);break;}
      std::cout << fuil << std::endl;
      std::cout << *current_fuil << std::endl;

      if (*current_fuil >= fuil){
        if (ore <= *current_ore && ore > 0){
          time = ore_per_sec * ore;

          std::cout << "This Is Ganna Take "<< time.count() <<"s and "<< fuil << " fuil " <<"Do You Want To Start[y:n]: ";
          std::cin >> ready;

          if (ready == 'y'){
            std::cout << "\nWorking...\n";
            std::this_thread::sleep_for(time);
            sml_matir += ore;
            *current_ore -= ore;
            std::cout << "\nDone!!\n";
            break;
          }
        }else{INVALIDINPUT("Bro Do Not Miss Around\n");break;}
      }else{YELLOWMSG("\nYou Do Not Have Inogh Fuil\n");break;}

    }else {YELLOWMSG("\nYou Do Not Have That Ore Poor hhhh!!\n\n");break;}
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}

void show_smlt_ore(const Smilted_Matir sml_matir){
  std::cout << sml_matir.dim << std::endl;
  std::cout << sml_matir.iron << std::endl;
}

void tutorial(){
  BLUEMSG(so::capit("\n\n== Tutorial:\n"
  "==== 'wood/coal/stone/iron/dimends'==> to get the matirial.\n"
  "==== 'wp'    ==> Show Your weapons.\n"
  "==== 'tools' ==> Show Your Tools.\n"
  "==== 'rc'    ==> Show Your recources.\n"
  "==== 'points'==> Show Your Points\n"
  "==== 'smlt'  ==> Smilt The Ores\n"
  "==== 'craft' ==> craft some stuff.\n"
  "==== 'up'    ==> upgrade using points.\n"
  "==== 'fight' ==> fight and get points.\n"
  "==== 'help'  ==> Show The utorial again.\n\n\n"));
}
