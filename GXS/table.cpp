//
//  table.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include <iostream>
#include <stdlib.h>
#include "card.hpp"
#include "table.hpp"

void ctab(vector<card>& p1,vector<card>& p2,vector<card>& p3,vector<card>& t){//桌面
    int i;
    for(i=0;i<18;i++){
        t[p1[i].no]=p1[i];
        t[p2[i].no]=p2[i];
        t[p3[i].no]=p3[i];
    }
}

void ext(vector<card>& t,vector<card>& q){//可接的牌
    int m=0;
    for(int j=0;j<4;j++){
        int l=0;
        for(int k=1;k<12;k++){
            if(t[13*j+k].place==1&&t[13*j+k-1].place==0)
                t[13*j+k-1].place=3;
            if(t[13*j+k].place==1&&t[13*j+k+1].place==0)
                t[13*j+k+1].place=3;
            if(t[13*j+k].place!=1) l++;
        }
        if(l==11) t[13*j+6].place=3;
    }
    for(int i=0;i<18;i++){
        if(t[q[i].no].place==3){q[i].place=3;}
    }
    for(int i=0;i<54;i++){
        if(t[i].no==q[m].no) m++;
        else t[i].place=4;
    }
}

int extn(vector<card>& q){//可接牌数
    int x=0;
    for(int i=0;i<18;i++){
        if(q[i].place==3) x++;
    }
    return x;
}

void tabout(vector<card>& p1,vector<card>& p2,vector<card>& p3,vector<card>& t){//输出桌面
    int i,j;
    for(i=0;i<18;i++){
        t[p1[i].no]=p1[i];
        t[p2[i].no]=p2[i];
        t[p3[i].no]=p3[i];
    }
    for(i=1;i<14;i++){
        for(j=0;j<4;j++){
            if(t[j*13+i-1].place==1) t[j*13+i-1].outp();
            else cout<<"     ";
        }
        cout<<endl;
    }
}
