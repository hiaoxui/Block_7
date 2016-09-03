
//
//  evalue.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

//#include "evalue.hpp"
#include <iostream>
#include <stdlib.h>
#define C 0.8//连张系数
#define Jf 7//扣王分
#define Jp 7//出王分
#define Cp 9//龙首分
#define F 9//既扣分
#define Sf 3//扣牌压牌系数
#define Sp 1.5//出牌压牌系数
#include "card.h"

int abs(int a){
    return a>0?a:-a;
}

bool conti(card a,card b){//判断连张
    if(a.shape==b.shape){
        if(a.num<7&&(b.num==a.num-1||a.num==1)) return true;
        else if(a.num>7&&(b.num==a.num+1||a.num==13)) return true;
        else if(a.num==7&&abs(a.num-b.num)==1) return true;
        else return false;
    }
    else return false;
}

int contdown(int a,card q[]){//下连张
    int n=0;
    for(int i=a-1;i>=0;i--){
        if(q[i].num==q[i+1].num-1&&q[i].shape==q[i+1].shape) n++;
        else break;
    }
    return n;
}

int contup(int a,card q[]){//上连张
    int n=0;
    for(int i=a+1;i<18;i++){
        if(q[i].num==q[i-1].num+1&&q[i].shape==q[i-1].shape) n++;
        else break;
    }
    return n;
}

bool folded(int i,card q[]){//判断既扣
    bool a=false;
    int j;
    if(q[i].num<7){
        j=i+1;
        while(q[j].shape==q[i].shape&&q[j].num<7){
            if(q[j].place==2) {a=true;break;}
            j++;
        }
    }
    if(q[i].num>7){
        j=i-1;
        while(q[j].shape==q[i].shape&&q[j].num>7){
            if(q[j].place==2) {a=true;break;}
            j--;
        }
    }
    return a;
}

////////////////////////////////////////////////////////////////////////////////
void evaluep(card q[]){//计算出牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0,s=0;
        int p=0;
        //q[i].mark=0;
        if(q[i].place==3&&q[i].num<=7){
            j=i-1;
            while(q[j].shape==q[i].shape&&q[j].place==0&&j>=0){
                if(conti(q[i],q[j])) r=r+C;
                else{
                    r+=7+q[j].num-q[i].num;
                }
                //r+=7+q[j].num-q[i].num;
                p++;
                j--;
            }
            //if(contdown(i,q)==p) q[i].mark=Cp;
            //else  q[i].mark+=(Sp*s+abs(7-q[i].num)+r);
        }
        if(q[i].place==3&&q[i].num>=7){
            j=i+1;
            while(q[j].shape==q[i].shape&&q[j].place==0&&j<18){
                if(conti(q[i],q[j])) r=r+C;
                else{
                    r+=7+q[i].num-q[j].num;
                }
                //r+=7+q[i].num-q[j].num;
                p++;
                j++;
            }
            //if(contup(i,q)==p) q[i].mark=Cp;
            //else  q[i].mark+=(Sp*s+abs(7-q[i].num)+r);
        }
        q[i].mark=Sp*s+abs(7-q[i].num)+r;
        if(q[i].shape==4&&q[i].place==0) q[i].mark=Jp;
    }
}

void evaluep2(card q[]){//计算出牌牌力2
    int i,j;
    for(i=0;i<18;i++){
        float p=0,r=0,s=0;
        if(q[i].place==3){
            if(q[i].num<=7){
                j=i-1;
                while(q[j].shape==q[i].shape&&j>=0){
                    r++;
                    j--;
                }
                p-=C*contdown(i,q);
            }
            if(q[i].num>=7){
                j=i+1;
                while(q[j].shape==q[i].shape&&j<18){
                    r++;
                    j++;
                }
                p-=C*contup(i,q);
            }
            p+=r;
            if(q[i].num==7) s=(p+1)/(12-r);
            else if(q[i].num<7) s=(p+1)/(q[i].num-r-1);
            else s=(p+1)/(13.0-q[i].num-r);
            q[i].mark=Sp*s+abs(7-q[i].num);
        }
    }
}

void evaluef(card q[]){//计算扣牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0;
        if(q[i].place==0){
            if(folded(i,q)) {q[i].mark=F;continue;}
            if(q[i].shape==4) {q[i].mark=Jf;continue;}
            if(q[i].num<7){
                j=i-1;
                while(q[j].shape==q[i].shape&&j>=0){
                    r++;
                    j--;
                }
                q[i].mark=Sf*(float)(q[i].num-r-1)/(float)(r+1);
            }
            if(q[i].num>7){
                j=i+1;
                while(q[j].shape==q[i].shape&&j<18){
                    r++;
                    j++;
                }
                q[i].mark=Sf*(float)(13-q[i].num-r)/(float)(r+1);
            }
            q[i].mark+=abs(7-q[i].num);
        }
    }
}
//////////////////////////////////////////////////////////////////////////////



