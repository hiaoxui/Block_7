//
//  greedy.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/17.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "greedy.hpp"

void greedy(float para[],float prepara[]){
    int c[3]={0,0,0};
    float i;
    processg(c,para,prepara);
    i=0.5*(c[0]+c[2]);
    if(c[1]>=i){
        prepara[1]=para[1];
        para[1]+=1;
        cout<<c[0]<<" "<<c[1]<<" "<<c[2]<<endl;
        greedy(para,prepara);
    }
    else{
        cout<<c[0]<<" "<<c[1]<<" "<<c[2]<<endl;
        cout<<prepara[1]<<endl;
        return;
    }
}

void evaluepg(vector<card>& q,float para[]){//计算出牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0;
        //float s=0;
        int p=0;
        //q[i].mark=0;
        if(q[i].place==3&&q[i].num<=7){
            j=i-1;
            while(q[j].shape==q[i].shape&&q[j].place==0&&j>=0){
                if(conti(q[i],q[j])) r=r+para[0];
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
                if(conti(q[i],q[j])) r=r+para[0];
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
        q[i].mark=abs(7-q[i].num)+r;
        if(q[i].shape==4&&q[i].place==0) q[i].mark=para[1];
    }
}

void evaluepg0(vector<card>& q,float prepara[]){//计算出牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0,s=0;
        int p=0;
        //q[i].mark=0;
        if(q[i].place==3&&q[i].num<=7){
            j=i-1;
            while(q[j].shape==q[i].shape&&q[j].place==0&&j>=0){
                if(conti(q[i],q[j])) r=r+prepara[0];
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
                if(conti(q[i],q[j])) r=r+prepara[0];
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
        q[i].mark=abs(7-q[i].num)+r;
        if(q[i].shape==4&&q[i].place==0) q[i].mark=prepara[1];
    }
}

void evaluefg(vector<card>& q,float para[]){//计算扣牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0;
        if(q[i].place==0){
            if(folded(i,q)) {q[i].mark=para[4];continue;}
            if(q[i].shape==4) {q[i].mark=para[3];continue;}
            if(q[i].num<7){
                j=i-1;
                while(q[j].shape==q[i].shape&&j>=0){
                    r++;
                    j--;
                }
                q[i].mark=para[5]*(float)(q[i].num-r-1)/(float)(r+1);
            }
            if(q[i].num>7){
                j=i+1;
                while(q[j].shape==q[i].shape&&j<18){
                    r++;
                    j++;
                }
                q[i].mark=para[5]*(float)(13-q[i].num-r)/(float)(r+1);
            }
            q[i].mark+=abs(7-q[i].num);
        }
    }
}

void evaluefg0(vector<card>& q,float prepara[]){//计算扣牌牌力
    int i,j;
    for(i=0;i<18;i++){
        float r=0;
        if(q[i].place==0){
            if(folded(i,q)) {q[i].mark=prepara[4];continue;}
            if(q[i].shape==4) {q[i].mark=prepara[3];continue;}
            if(q[i].num<7){
                j=i-1;
                while(q[j].shape==q[i].shape&&j>=0){
                    r++;
                    j--;
                }
                q[i].mark=prepara[5]*(float)(q[i].num-r-1)/(float)(r+1);
            }
            if(q[i].num>7){
                j=i+1;
                while(q[j].shape==q[i].shape&&j<18){
                    r++;
                    j++;
                }
                q[i].mark=prepara[5]*(float)(13-q[i].num-r)/(float)(r+1);
            }
            q[i].mark+=abs(7-q[i].num);
        }
    }
}
