//
//  deal.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "deal.hpp"
#include <iostream>
#include <stdlib.h>
#include "card.hpp"

void cdeal(vector<card>& p1,vector<card>& p2,vector<card>& p3,int& r,int u){//电脑发牌
    int a[54],b[54];
    int t,i,j;
    srand(time(NULL)+u);
    card c[54];
    for(i=0;i<54;i++) b[i]=i;
    for(i=0;i<54;i++){//六哥发牌法
        a[i]=rand()%(54-i);
        t=b[a[i]];
        for(j=a[i];j<53-i;j++) b[j]=b[j+1];
        a[i]=t;
        switch(a[i]/13){
            case 0:c[i].shape=0;break;
            case 1:c[i].shape=1;break;
            case 2:c[i].shape=2;break;
            case 3:c[i].shape=3;break;
            case 4:c[i].shape=4;break;
            default:cout<<"error";
        }
        if(c[i].shape==4) c[i].num=0;
        else c[i].num=a[i]%13+1;
        c[i].no=a[i];
        if(a[i]==6) r=i%3;
    }
    for(i=0;i<18;i++){
        p1[i]=c[(3*i)%54];
        p2[i]=c[(3*i+1)%54];
        p3[i]=c[(3*i+2)%54];
    }
}

void coll(vector<card>& p){//理牌
    int i,j,k;
    card t;
    for(i=0;i<18;i++){
        t=p[i];
        for(j=0;j<i;j++){
            if(p[i].no<p[j].no){
                for(k=i;k>j;k--) p[k]=p[k-1];
                p[j]=t;
                break;
            }
        }
    }
}

void deal(vector<card>& p1,vector<card>& p2,vector<card>& p3){//发牌
    int a[54],b[54];
    int t,i,j,r=0;
    srand(time(NULL));
    card c[54];
    for(i=0;i<54;i++) b[i]=i;
    for(i=0;i<54;i++){//六哥发牌法
        a[i]=rand()%(54-i);
        t=b[a[i]];
        for(j=a[i];j<53-i;j++) b[j]=b[j+1];
        a[i]=t;
        switch(a[i]/13){
            case 0:c[i].shape=0;break;
            case 1:c[i].shape=1;break;
            case 2:c[i].shape=2;break;
            case 3:c[i].shape=3;break;
            case 4:c[i].shape=4;break;
            default:cout<<"error";
        }
        if(c[i].shape==4) c[i].num=0;
        else c[i].num=a[i]%13+1;
        c[i].no=a[i];
        if(a[i]==6) r=i%3;
    }
    for(i=0;i<18;i++){//保证p1拿到黑桃7
        p1[i]=c[(3*i+r)%54];
        p2[i]=c[(3*i+r+1)%54];
        p3[i]=c[(3*i+r+2)%54];
    }
}

