//
//  play.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "play.hpp"
#include <iostream>
#include <stdlib.h>
#include "card.hpp"

#define J 0.5

int cardname(){
    string cdn;
    int s,n;
    cin>>cdn;
    switch(cdn[0]){
        case 115:case 83:s=0;break;
        case 104:case 72:s=1;break;
        case 100:case 68:s=2;break;
        case 99:case 67:s=3;break;
        case 112:case 80:s=4;break;
        default:s=5;
            cout<<"ERROR!"<<endl;
            return -1;
    }
    switch(cdn[1]){
        case 65:n=1;return s*13+n;break;
        case 49:n=9;return s*13+n;break;
        case 74:n=10;return s*13+n;break;
        case 81:n=11;return s*13+n;break;
        case 75:n=12;return s*13+n;break;
        case 97:n=0;return s*13+n;break;
        default :n=cdn[1]-49;
            if(cdn[1]<49||cdn[1]>57){
                cout<<"ERROR!"<<endl;
                return -1;
            }
            else return s*13+n;
    }
}

void cplay(vector<card>& q,vector<card>& t,int trn,float &f){//电脑出牌
    int i;
    if(trn==1){
        for(i=0;i<7;i++){
            if(q[i].no==6) {
                q[i].place=1;
                break;
            }
        }
    }
    else{
        int pri=0,a=0;
        for(i=0;i<18;i++){
            if(q[i].place==3||(q[i].shape==4&&q[i].place==0)){
                a++;
                if(q[i].mark>=q[pri].mark||a==1) pri=i;
            }
        }
        q[pri].place=1;
        //q[pri].outp();
        if(q[pri].shape==4) f=f+J;
    }
}

void tplay(vector<card>& q,int trn,float &f){//电脑出牌
    int i;
    int pri=0;
    for(i=0;i<18;i++){
        if(q[i].place==3||(q[i].shape==4&&q[i].place==0)){
            if(q[i].mark>=q[pri].mark) pri=i;
        }
    }
    q[pri].place=1;
    if(q[pri].shape==4) f=f+J;
}

void cfold(vector<card>& q,float &f){//电脑扣牌
    int i;
    int pri=0,x=0;
    for(i=0;i<18;i++){
        if(q[i].place==0){
            x++;
            if(x==1||q[i].mark>=q[pri].mark) pri=i;
        }
    }
    if(q[pri].shape!=4){
        q[pri].place=2;
        f=f+1;
    }
    else {
        q[pri].place=1;
        f=f+J;
    }
    //q[pri].outp();
}

void fold(vector<card>& q,int &f){//扣牌
    cout<<"NO LEGAL EXTENSION!"<<endl<<"Please fold a card:";
    int n,i;
    bool e=false;
    n=cardname();
    if(n==-1) fold(q,f);
    else {
        for(i=0;i<18;i++){
            if(q[i].shape==4&&n==52&&q[i].place==0){e=true;q[i].place=1;break;}
            if(q[i].place==0&&q[i].no==n){e=true;q[i].place=2;break;}
        }
        if(e==false) {cout<<"WRONG CARD!"<<endl;fold(q,f);}
        else if(n!=52) f++;
        else f+=J;
    }
}

void play(vector<card>& q/*手牌*/,vector<card>& t/*桌面的牌*/,int trn/*出牌序号*/){//出牌
    int n,i;
    if(trn==1) cout<<"Please lead the S7:";
    else cout<<"Please play a card:";
    bool e=false,f=false;
    n=cardname();
    if(n==-1) play(q,t,trn);
    else {
        for(i=0;i<18;i++){
            for(int j=0;j<4;j++){
                int l=0;
                for(int k=1;k<12;k++){
                    if(t[13*j+k].place==1&&t[13*j+k-1].place==0)
                        t[13*j+k-1].place=3;
                    else if(t[13*j+k].place==1&&t[13*j+k+1].place==0)
                        t[13*j+k+1].place=3;
                    if(t[13*j+k].place==0) l++;
                }
                if(l==11) t[13*j+6].place=3;
            }
            q[i]=t[q[i].no];
            if(q[i].place==0&&q[i].no==n) e=true;
            if(q[i].shape==4&&n>=52&&q[i].place==0) {e=true;f=true;break;}
            if(q[i].place==3&&q[i].no==n){e=true;f=true;break;}
        }
        if(e==false) {cout<<"WRONG CARD!"<<endl;play(q,t,trn);}
        else if(trn==1&&n!=6){cout<<"ILLEGAL LEAD!"<<endl;play(q,t,trn);}
        else if(f==false) {cout<<"ILLEGAL EXTENSION!"<<endl;play(q,t,trn);}
        else {
            for(int j=0;j<18;j++){
                if(q[j].no==n){q[j].place=1;break;}
                if(n==52&&q[j].shape==4){q[j].place=1;break;}
            }
        }
    }
}



