//
//  process.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/12.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "process.hpp"

#define N 1000000
#define dmax 10

using namespace std;

/*
 void score(float &f1,float &f2,float &f3){//得分
 float r;
 r=(f1+f2+f3)/3;
 f1-=r;
 f2-=r;
 f3-=r;
 }
 */

void judge(int t[],float f1,float f2,float f3){//判定胜负
    float r;
    r=(f1+f2+f3)/3.0;
    f1-=r;
    f2-=r;
    f3-=r;
    if(f1<=0) t[0]+=1;
    if(f2<=0) t[1]+=1;
    if(f3<=0) t[2]+=1;
}

void fout(vector<card>& q){
    for(int i=0;i<18;i++){
        if(q[i].place==2) q[i].outp();
    }
}

void process(int c[]){
    int turn,i,k,r,u;
    //int c[3]={0,0,0};//对每家胜局计数
    vector<card> t(54,card());
    vector<card> q[3]{vector<card>(18,card()),vector<card>(18,card()),vector<card>(18,card())};
    for(k=0;k<N;k++){
        turn=0;
        float f[3]={0,0,0};
        cdeal(q[0],q[1],q[2],r,u);
        coll(q[0]);
        coll(q[1]);
        coll(q[2]);
        for(i=0;i<18;i++){
            t[q[0][i].no]=q[0][i];
            t[q[1][i].no]=q[1][i];
            t[q[2][i].no]=q[2][i];
        }
        for(i=0;i<18;i++){
            turn++;
            /*cout<<endl<<turn<<endl;
            for(int w=0;w<18;w++){
                if(q[0][w].place==0||q[0][w].place==3) q[0][w].outp();
            }
            cout<<endl;*/
            ext(t,q[r]);
            if(extn(q[r])!=0){
                if(r==1)evaluep1(q[1]);
                else if(r==2)evaluep11(q[2]);
                else if(r==0)evaluep11(q[0]);
                cplay(q[r],t,turn,f[r]);
            }
            else {
                if(r==1)evaluef(q[1]);
                else if(r==2)evaluef(q[2]);
                else if(r==0)evaluef(q[0]);
                //evaluef(q[r]);
                cfold(q[r],f[r]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            /*cout<<endl<<turn<<endl;
            for(int w=0;w<18;w++){
                if(q[1][w].place==0||q[1][w].place==3) q[1][w].outp();
            }
            cout<<endl;*/
            ext(t,q[(r+1)%3]);
            if(extn(q[(r+1)%3])!=0){
                if(r==0)evaluep1(q[1]);
                else if(r==1)evaluep11(q[2]);
                else if(r==2)evaluep11(q[0]);
                cplay(q[(r+1)%3],t,turn,f[(r+1)%3]);
            }
            else {
                if(r==0)evaluef(q[1]);
                else if(r==1)evaluef(q[2]);
                else if(r==2)evaluef(q[0]);
                //evaluef(q[(r+1)%3]);
                cfold(q[(r+1)%3],f[(r+1)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            /*cout<<endl<<turn<<endl;
            for(int w=0;w<18;w++){
                if(q[2][w].place==0||q[2][w].place==3) q[2][w].outp();
            }
            cout<<endl;*/
            ext(t,q[(r+2)%3]);
            if(extn(q[(r+2)%3])!=0){
                if(r==2)evaluep1(q[1]);
                else if(r==0)evaluep11(q[2]);
                else if(r==1)evaluep11(q[0]);
                cplay(q[(r+2)%3],t,turn,f[(r+2)%3]);
            }
            else {
                if(r==2)evaluef(q[1]);
                else if(r==0)evaluef(q[2]);
                else if(r==1)evaluef(q[0]);
                //evaluef(q[(r+2)%3]);
                cfold(q[(r+2)%3],f[(r+2)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
        }
        //score(f[0],f[1],f[2]);
        judge(c,f[0],f[1],f[2]);
        u+=rand();
        u+=k*k+382*k;
    }
    //cout<<c[0]<<endl<<c[1]<<endl<<c[2]<<endl;
    //return c;
}

void processg(int c[],float para[],float prepara[]){
    int turn,i,k,r,u;
    //int c[3]={0,0,0};//对每家胜局计数
    vector<card> t(54,card());
    vector<card> q[3]{vector<card>(18,card()),vector<card>(18,card()),vector<card>(18,card())};
    for(k=0;k<N;k++){
        turn=0;
        float f[3]={0,0,0};
        cdeal(q[0],q[1],q[2],r,u);
        coll(q[0]);
        coll(q[1]);
        coll(q[2]);
        for(i=0;i<18;i++){
            t[q[0][i].no]=q[0][i];
            t[q[1][i].no]=q[1][i];
            t[q[2][i].no]=q[2][i];
        }
        for(i=0;i<18;i++){
            turn++;
            ext(t,q[r]);
            if(extn(q[r])!=0){
                switch(r){
                    case 1:evaluepg(q[1],para);break;
                    case 0:evaluepg0(q[0],prepara);break;
                    case 2:evaluepg0(q[2],prepara);break;
                }
                cplay(q[r],t,turn,f[r]);
            }
            else {
                switch(r){
                    case 1:evaluefg(q[1],para);break;
                    case 0:evaluefg0(q[0],prepara);break;
                    case 2:evaluefg0(q[2],prepara);break;
                }
                cfold(q[r],f[r]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            ext(t,q[(r+1)%3]);
            if(extn(q[(r+1)%3])!=0){
                switch(r){
                    case 0:evaluepg(q[1],para);break;
                    case 2:evaluepg0(q[0],prepara);break;
                    case 1:evaluepg0(q[2],prepara);break;
                }
                cplay(q[(r+1)%3],t,turn,f[(r+1)%3]);
            }
            else {
                switch(r){
                    case 0:evaluefg(q[1],para);break;
                    case 2:evaluefg0(q[0],prepara);break;
                    case 1:evaluefg0(q[2],prepara);break;
                }
                cfold(q[(r+1)%3],f[(r+1)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            ext(t,q[(r+2)%3]);
            if(extn(q[(r+2)%3])!=0){
                switch(r){
                    case 2:evaluepg(q[1],para);break;
                    case 1:evaluepg0(q[0],prepara);break;
                    case 0:evaluepg0(q[2],prepara);break;
                }
                cplay(q[(r+2)%3],t,turn,f[(r+2)%3]);
            }
            else {
                switch(r){
                    case 2:evaluefg(q[1],para);break;
                    case 1:evaluefg0(q[0],prepara);break;
                    case 0:evaluefg0(q[2],prepara);break;
                }
                cfold(q[(r+2)%3],f[(r+2)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
        }
        //score(f[0],f[1],f[2]);
        judge(c,f[0],f[1],f[2]);
        u+=rand();
        u+=k;
    }
    //cout<<c[0]<<endl<<c[1]<<endl<<c[2]<<endl;
    //return c;
}
/*
void processt(int c[]){
    int turn,i,k,r;
    //int c[3]={0,0,0};//对每家胜局计数
    vector<card> t(54,card());
    vector<card> q[3]{vector<card>(18,card()),vector<card>(18,card()),vector<card>(18,card())};
    state s;
    for(k=0;k<N;k++){
        r=0;
        turn=0;
        float f[3]={0,0,0};
        deal(q[0],q[1],q[2]);
        coll(q[0]);
        coll(q[1]);
        coll(q[2]);
        for(i=0;i<18;i++){
            t[q[0][i].no]=q[0][i];
            t[q[1][i].no]=q[1][i];
            t[q[2][i].no]=q[2][i];
        }
        for(i=0;i<18;i++){
            s.table=t;
            s.player[0]=q[0];
            s.player[1]=q[1];
            s.player[2]=q[2];
            for(int w=0;w<3;w++) s.folded[w]=f[w];
            turn++;
            ext(t,q[0]);
            if(turn>22) tree((55-turn)/3,s);
            else tree(10,s);
            if(extn(q[0])!=0){
                for(int w=0;w<18;w++){
                    if(q[0][w].place==10){
                        q[0][w].place=1;
                        if(q[0][w].shape==4) f[0]+=0.5;
                    }
                }
            }
            else{
                for(int w=0;w<18;w++){
                    if(q[0][w].place==10){
                        if(q[0][w].shape==4) {f[0]+=0.5;q[0][w].place=1;}
                        else {f[0]+=1;q[0][w].place=2;}
                    }
                }
            }
            ctab(q[0],q[1],q[2],t);
            
            turn++;
            ext(t,q[(r+1)%3]);
            if(extn(q[(r+1)%3])!=0){
                if(r==0)evaluep(q[1]);
                else if(r==1)evaluep0(q[2]);
                else if(r==2)evaluep0(q[0]);
                cplay(q[(r+1)%3],t,turn,f[(r+1)%3]);
            }
            else {
                if(r==0)evaluef(q[1]);
                cfold(q[(r+1)%3],f[(r+1)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            ext(t,q[(r+2)%3]);
            if(extn(q[(r+2)%3])!=0){
                if(r==2)evaluep(q[1]);
                else if(r==0)evaluep0(q[2]);
                else if(r==1)evaluep0(q[0]);
                cplay(q[(r+2)%3],t,turn,f[(r+2)%3]);
            }
            else {
                if(r==2)evaluef(q[1]);
                cfold(q[(r+2)%3],f[(r+2)%3]);
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
        }
        //score(f[0],f[1],f[2]);
        judge(c,f[0],f[1],f[2]);
        r+=rand();
        r+=k;
    }
    //cout<<c[0]<<endl<<c[1]<<endl<<c[2]<<endl;
    //return c;
}
*/