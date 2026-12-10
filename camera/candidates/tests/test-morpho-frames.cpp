#include "FrameCopy.h"
#include <cassert>
#include <vector>
#include <climits>
int main() {
 using nikel_morpho::copyRows;
 for (size_t w=2;w<=128;w+=2) for(size_t h=1;h<=33;++h) {
  size_t ss=w+13,ds=w+7;
  std::vector<uint8_t> src(ss*h,0xda),dst(ds*h,0xbc);
  for(size_t row=0;row<h;++row) for(size_t col=0;col<w;++col) src[row*ss+col]=(row*7+col)%256;
  assert(copyRows(dst.data(),dst.size(),ds,src.data(),src.size(),ss,w,h));
  for(size_t row=0;row<h;++row) for(size_t col=0;col<ds;++col)
   assert(dst[row*ds+col] == (col<w ? src[row*ss+col] : 0xbc));
  assert(!copyRows(dst.data(),ds*(h-1)+w-1,ds,src.data(),src.size(),ss,w,h));
  assert(!copyRows(dst.data(),dst.size(),ds,src.data(),ss*(h-1)+w-1,ss,w,h));
  assert(!copyRows(dst.data(),dst.size(),w-1,src.data(),src.size(),ss,w,h));
  assert(!copyRows(dst.data(),dst.size(),ds,src.data(),src.size(),ss,w,SIZE_MAX));
 }
 assert(!copyRows(nullptr,4,2,nullptr,4,2,2,2));
}
