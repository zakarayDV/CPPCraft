#include <math.h>

void round_ref(float& num){
  num = round(num);
}
template<typename T>
T to_zero(T num){
  if (num >= 0){
    return num;
  }else{return num = 0;}
}
