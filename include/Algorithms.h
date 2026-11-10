#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include "FurnitureRequest.h"
class Algorithms {public:
 static FurnitureRequest* linearSearch(FurnitureRequest** a,int n,int id){if(!a||n<=0)return nullptr;for(int i=0;i<n;++i)if(a[i]&&a[i]->requestId==id)return a[i];return nullptr;}
 static void insertionSortByQuantity(FurnitureRequest** a,int n){if(!a||n<2)return;for(int i=1;i<n;++i){FurnitureRequest* key=a[i];int j=i-1;while(j>=0&&a[j]->quantity>key->quantity){a[j+1]=a[j];--j;}a[j+1]=key;}}
};
#endif
