//
//  evalue.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "evalue.hpp"
#include <iostream>
#include <stdlib.h>
/*#define C 0.8//连张系数
#define C0 0.4
#define Jf 7//扣王分
#define Jp 1//出王分
#define Jp0 1
#define Cp 9//龙首分
#define F 9//既扣分
#define Sf 3//扣牌压牌系数
#define Sp 1.5//出牌压牌系数*/
#include "card.hpp"
//#include "neuralnet.hpp"

float C=0.8;//连张系数
float C0=0.4;
float Jf=7;//扣王分
float Jp=7;//出王分
float Jp0=1;
float Cp=9;//龙首分
float F=9;//既扣分
float Sf=3;//扣牌压牌系数
float Sp=1.5;//出牌压牌系数
float M=600;//出七常数项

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

int contdown(int a,vector<card>& q){//下连张
    int n=0;
    for(int i=a-1;i>=0;i--){
        if(q[i].num==q[i+1].num-1&&q[i].shape==q[i+1].shape) n++;
        else break;
    }
    return n;
}

int contup(int a,vector<card>& q){//上连张
    int n=0;
    for(int i=a+1;i<18;i++){
        if(q[i].num==q[i-1].num+1&&q[i].shape==q[i-1].shape) n++;
        else break;
    }
    return n;
}

bool folded(int i,vector<card>& q){//判断既扣
    bool a=false;
    int j;
    if(q[i].num<6){
        j=i+1;
        while(q[j].shape==q[i].shape&&q[j].num<7){
            if(q[j].place==2) {a=true;break;}
            j++;
        }
    }
    if(q[i].num>8){
        j=i-1;
        while(q[j].shape==q[i].shape&&q[j].num>7){
            if(q[j].place==2) {a=true;break;}
            j--;
        }
    }
    return a;
}

int folded1(int i,vector<card> q,vector<card> t){
    int a=0;
    if(q[i].shape==4){
        if(q[i].place==1) a=1;
    }
    else{
        int j,k;
        k=q[i].shape*13+6;
        if(q[i].num<6){
            j=q[i].no+1;
            while(j<k){
                if(t[j].place==2){a=2;break;}
                j++;
            }
        }
        if(q[i].num>8){
            j=q[i].no-1;
            while(j>k){
                if(t[j].place==2){a=2;break;}
                j--;
            }
        }
        if(q[i].place==2) a=2;
    }
    return a;
}

////////////////////////////////////////////////////////////////////////////////
void evaluep(vector<card>& q){//计算出牌牌力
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

void evaluep0(vector<card>& q){//计算出牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0,s=0;
        int p=0;
        //q[i].mark=0;
        if(q[i].place==3&&q[i].num<=7){
            j=i-1;
            while(q[j].shape==q[i].shape&&q[j].place==0&&j>=0){
                if(conti(q[i],q[j])) r=r+C0;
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
                if(conti(q[i],q[j])) r=r+C0;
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
        if(q[i].shape==4&&q[i].place==0) q[i].mark=Jp0;
    }
}

void evaluep1(vector<card>& q){
    int i,j,m,x,y;
    //q[15].place=2;
    for(i=0;i<18;i++){
        int k=1,l=1;
        if(q[i].place==3){
            q[i].mark=0;
            if(q[i].num<=7){
                m=i-1;
                for(j=q[i].num-1;j>0;j--){
                    if(m<0&&q[m].num==j&&q[m].place==2) break;
                    k*=2;
                    if(m>=0&&q[m].shape==q[i].shape){
                        if(q[m].num==j) {
                            k+=1;
                            m--;
                        }
                    }
                }
                q[i].mark+=markss[k];
                x=markss[k];
                //cout<<k<<" ";
                //q[i].outp();
            }
            if(q[i].num>=7){
                m=i+1;
                for(j=q[i].num+1;j<14;j++){
                    if(m>17&&q[m].num==j&&q[m].place==2) break;
                    l*=2;
                    if(m<=17&&q[m].shape==q[i].shape){
                        if(q[m].num==j) {
                            l+=1;
                            m++;
                        }
                    }
                }
                q[i].mark+=markss[l];
                y=markss[l];
                //cout<<l<<" ";
                //q[i].outp();
            }
        }        
        else if(q[i].place==0&&q[i].shape==4) q[i].mark=markss[1];
    }
}

void evaluep11(vector<card>& q){
    int i,j,m;
    for(i=0;i<18;i++){
        int k=1,l=1;
        if(q[i].place==3){
            q[i].mark=0;
            if(q[i].num<=7){
                m=i-1;
                for(j=q[i].num-1;j>0;j--){
                    //if(q[m].num==j&&q[m].place==2) break;
                    k*=2;
                    if(m>0&&q[m].shape==q[i].shape){
                        if(q[m].num==j&&q[m].place!=2) {
                            k+=1;
                            m--;
                        }
                    }
                }
                q[i].mark+=markss[k];
                //cout<<k<<" ";
                //q[i].outp();
            }
            if(q[i].num>=7){
                m=i+1;
                for(j=q[i].num+1;j<14;j++){
                    //if(q[m].num==j&&q[m].place==2) break;
                    l*=2;
                    if(m<17&&q[m].shape==q[i].shape){
                        if(q[m].num==j&&q[m].place!=2) {
                            l+=1;
                            m++;
                        }
                    }
                }
                q[i].mark+=markss[l];
                //cout<<l<<" ";
                //q[i].outp();
            }
        }
        else if(q[i].place==0&&q[i].shape==4) q[i].mark=markss[1];
    }
}

void evaluept(vector<card>& q,vector<card>& t){
    int i,j,m;
    for(i=0;i<18;i++){
        int k=1,l=1,s=q[i].shape;
        if(q[i].place==3){
            q[i].mark=0;
            if(q[i].num<=7){
                m=i-1;
                for(j=q[i].num-1;j>0;j--){
                    if(t[j-1+13*s].place==2) break;
                    k*=2;
                    //if(t[j-1+13*s].place==2) break;
                    if(m>0&&q[m].shape==q[i].shape){
                        if(q[m].num==j&&q[m].place!=2) {
                            k+=1;
                            m--;
                        }
                        else if(q[m].num==j&&q[m].place==2) break;
                    }
                }
                q[i].mark+=markss[k];
                //cout<<k<<" ";
                //q[i].outp();
            }
            if(q[i].num>=7){
                m=i+1;
                for(j=q[i].num+1;j<14;j++){
                    if(t[j-1+13*s].place==2) break;
                    l*=2;
                    //if(t[j-1+13*s].place==2) break;
                    if(m<17&&q[m].shape==q[i].shape){
                        if(q[m].num==j&&q[m].place!=2) {
                            l+=1;
                            m++;
                        }
                        else if(q[m].num==j&&q[m].place==2) break;
                    }
                }
                q[i].mark+=markss[l];
                //cout<<l<<" ";
                //q[i].outp();
            }
        }
        else if(q[i].place==0&&q[i].shape==4) q[i].mark=markss[1];
    }
}

void evaluep2(vector<card>& q){//计算出牌牌力2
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

void evaluef1(vector<card>& q){
    int i,j,m;
    for(i=0;i<18;i++){
        int k=1,l=1;
        if(q[i].place==0){
            if(folded(i,q)||q[i].shape==4) q[i].mark=marksf[0];
            else{
                if(q[i].num<7){
                    m=i-1;
                    for(j=q[i].num-1;j>0;j--){
                        k*=2;
                        if(m>0&&q[m].shape==q[i].shape&&q[m].place!=2){
                            if(q[m].num==j) {
                                k+=1;
                                m--;
                            }
                        }
                    }
                    q[i].mark=markss[k];
                    //cout<<k<<" ";
                    //q[i].outp();
                }
                else if(q[i].num>7){
                    m=i+1;
                    for(j=q[i].num+1;j<14;j++){
                        l*=2;
                        if(m<17&&q[m].shape==q[i].shape&&q[m].place!=2){
                            if(q[m].num==j) {
                                l+=1;
                                m++;
                            }
                        }
                    }
                    q[i].mark=markss[l];
                    //cout<<l<<" ";
                    //q[i].outp();
                }
            }
        }
        //else if(q[i].place==0&&q[i].shape==4) q[i].mark=marksf[0];
    }
}

void evaluef(vector<card>& q){//计算扣牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0;
        if(q[i].place==0){
            if(folded(i,q)) {q[i].mark=F;continue;}
            if(q[i].shape==4) {q[i].mark=F;continue;}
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



