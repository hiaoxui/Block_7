
//
//  gametree.cpp
//  23 憋七1.1.2    日
//
//  Created by zhaohongying on 15/12/17.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "gametree.hpp"

#define dmax 58//搜索深度
#define Fmin -100//扣牌剪枝限
#define Pmin -1000//出牌剪枝限
#define Ee 0.5
#define Ec 0.5
#define Ef 1
#define Ef1 0.5
#define Ej 0.5
#define Eu 0.3
#define J 0.5

int foldn(cards& q){
    evaluef(q);
    int i,j=0;
    for(i=0;i<18;i++){
        if(q[i].place==0&&q[i].mark>=Fmin) {j++;}
    }
    return j;
}

int extn1(cards& q){//可接牌数
    int x=0;
    evaluep1(q);
    for(int i=0;i<18;i++){
        if((q[i].place==3||(q[i].place==0&&q[i].shape==4))&&q[i].mark>=Pmin) {x++;}
    }
    return x;
}

void csearch(cards& q1,cards& q2,cards& q3,vector<card>& t,int trn,float f[]){
    if(trn==1) {cplay(q1,t,trn,f[0]);return;}
    int r=(55-trn)%3;
    ext(t,q1);
    state s;
    s.table=t;
    s.player[0]=q1;
    s.player[1]=q2;
    s.player[2]=q3;
    for(int w=0;w<3;w++) s.folded[w]=f[w];
    tree1(dmax,s,dmax,0,trn);
    //if(trn>55-3*dmax) tree((55-trn)/3,s,(55-trn)/3,r);else tree(dmax,s,dmax,r);
    //if(trn>55-dmax) tree1(55-trn,s,55-trn,0);
    //else tree1(dmax,s,dmax,0);
    if(extn(q1)!=0){
        int x=0;
        for(int w=0;w<18;w++){
            if(s.player[0][w].place==10){
                x++;
                q1[w].place=1;
                if(s.player[0][w].shape==4) f[0]+=J;
                break;
            }
        }
        if(x==0){evaluep1(q1);cplay(q1,t,trn,f[0]);}
    }
    else{
        int x=0;
        for(int w=0;w<18;w++){
            if(s.player[0][w].place==10){
                x++;
                if(s.player[0][w].shape==4) {f[0]+=0.5;q1[w].place=1;}
                else {f[1]+=1;q1[w].place=2;}
                break;
            }
        }
        if(x==0){evaluef(q1);cfold(q1,f[0]);}
    }
}

void processt(int c[]){
    int turn,i,k,r=1,u;
    vector<card> t(54,card());
    vector<card> q[3]{cards(18,card()),cards(18,card()),cards(18,card())};;
    state s;
    for(k=0;k<1000;k++){
        turn=0;
        float f[3]={0,0,0};
        cdeal(q[0],q[1],q[2],r,u);
        if(r!=0){
            while(r!=0){
                u+=rand();
                cdeal(q[0],q[1],q[2],r,u);
            }
        }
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
            //cout<<endl;cout<<turn<<" "<<endl;for(int w=0;w<18;w++) {if(q[0][w].place==0||q[0][w].place==3)q[0][w].outp();}
            csearch(q[0],q[1],q[2],t,turn,f);
            ctab(q[0],q[1],q[2],t);
            
            turn++;
            //cout<<endl;cout<<turn<<" "<<endl;for(int w=0;w<18;w++) {if(q[1][w].place==0||q[1][w].place==3)q[1][w].outp();}
            ext(t,q[1]);
            if(extn(q[1])!=0){
                evaluep(q[1]);
                cplay(q[1],t,turn,f[1]);
            }
            else {
                evaluef(q[1]);
                cfold(q[1],f[1]);
            }
            ctab(q[0],q[1],q[2],t);
            
            turn++;
            //cout<<endl;cout<<turn<<" "<<endl;for(int w=0;w<18;w++) {if(q[2][w].place==0||q[2][w].place==3)q[2][w].outp();}
            ext(t,q[2]);
            if(extn(q[2])!=0){
                evaluep(q[2]);
                cplay(q[2],t,turn,f[2]);
            }
            else {
                evaluef(q[2]);
                cfold(q[2],f[2]);
            }
            ctab(q[0],q[1],q[2],t);
        }
        judge(c,f[0],f[1],f[2]);
        u+=rand();
        u+=k;
    }
}

void processt2(int c[]){
    int turn,i,k,r,u;
    //int c[3]={0,0,0};//对每家胜局计数
    vector<card> t(54,card());
    vector<card> q[3]{vector<card>(18,card()),vector<card>(18,card()),vector<card>(18,card())};
    for(k=0;k<1;k++){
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
            cout<<endl<<turn<<endl;for(int w=0;w<18;w++){if(q[r][w].place==0||q[r][w].place==3) q[r][w].outp();}cout<<endl;
            ext(t,q[r]);
            if(r==0) csearch(q[0],q[1],q[2],t,turn,f);
            else{
                if(extn(q[r])!=0){
                    if(r==2)evaluep(q[2]);
                    else if(r==1)evaluep(q[1]);
                    cplay(q[r],t,turn,f[r]);
                }
                else {
                    evaluef(q[r]);
                    cfold(q[r],f[r]);
                }
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            cout<<endl<<turn<<endl;for(int w=0;w<18;w++){if(q[(r+1)%3][w].place==0||q[(r+1)%3][w].place==3) q[(r+1)%3][w].outp();}cout<<endl;
            ext(t,q[(r+1)%3]);
            if(r==2) csearch(q[0],q[1],q[2],t,turn,f);
            else{
                if(extn(q[(r+1)%3])!=0){
                    if(r==1)evaluep(q[2]);
                    else if(r==0)evaluep(q[1]);
                    cplay(q[(r+1)%3],t,turn,f[(r+1)%3]);
                }
                else {
                    evaluef(q[(r+1)%3]);
                    cfold(q[(r+1)%3],f[(r+1)%3]);
                }
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
            
            turn++;
            cout<<endl<<turn<<endl;for(int w=0;w<18;w++){if(q[(r+2)%3][w].place==0||q[(r+2)%3][w].place==3) q[(r+2)%3][w].outp();}cout<<endl;
            ext(t,q[(r+2)%3]);
            if(r==1) csearch(q[0],q[1],q[2],t,turn,f);
            else{
                if(extn(q[(r+2)%3])!=0){
                    if(r==0)evaluep(q[2]);
                    else if(r==2)evaluep(q[1]);
                    cplay(q[(r+2)%3],t,turn,f[(r+2)%3]);
                }
                else {
                    evaluef(q[(r+2)%3]);
                    cfold(q[(r+2)%3],f[(r+2)%3]);
                }
            }
            ctab(q[r],q[(r+1)%3],q[(r+2)%3],t);
        }
        //score(f[0],f[1],f[2]);
        judge(c,f[0],f[1],f[2]);
        //cout<<r<<endl;
        //u+=rand();
        u+=k*k+7623+223*k;
        
    }
    //cout<<c[0]<<endl<<c[1]<<endl<<c[2]<<endl;
    //return c;
}

/*
void getsingle(state& q,int a){
    int i;
    int d0=q.player[a][0].num<7?(q.getedge()[q.player[a][0].shape*2]-q.player[a][0].num)
                               :(q.player[a][0].num-q.getedge()[q.player[a][0].shape*2+1]);
    int d17;
    if(q.player[a][17].shape!=4)
        d17=q.player[a][17].num<7?(q.getedge()[q.player[a][17].shape*2]-q.player[a][17].num)
                                 :(q.player[a][17].num-q.getedge()[q.player[a][17].shape*2+1]);
    if((q.player[a][0].num<7&&q.player[a][0].num>2)||(q.player[a][0].num>7&&q.player[a][0].num<12))
        q.player[a][0].mark=-1;
    if(((q.player[a][17].num<7&&q.player[a][17].num>2)||(q.player[a][17].num>7&&q.player[a][17].num<12))&&q.player[a][17].shape!=4)
        q.player[a][17].mark=-1;
    for(i=1;i<17;i++){
        if(q.player[a][i].shape!=q.player[a][i-1].shape&&(q.player[a][i].num<7&&q.player[a][i].num>2))
            q.player[a][i].mark=-1;
        else if(q.player[a][i].shape!=q.player[a][i+1].shape&&(q.player[a][i].num>7&&q.player[a][i].num<12))
            q.player[a][i].mark=-1;
        if(q.player[a][i].shape==4) q.player[a][i].mark=0;
    }
}
*/

void getsingle(cards& q){
    int i,j=0;
    for(i=0;i<2;i++){
        if(q[17-i].shape==4) j++;
    }
    for(i=0;i<17-j;i++){
        if(q[i].place==3&&q[i].num>=7&&q[i+1].shape!=q[i].shape){
            
        }
    }
}

int sswr(float a){
    int b;
    b=a;
    if(a-b>=0.5) return b+1;
    else return b;
}

float esti2(state s,int a){
    int e=0,c=0,f=0,f1=0,j=0,u=0;
    int i;
    float v;
    for(i=0;i<18;i++){
        if(s.player[a][i].place==3){
            e++;
            if(s.player[a][i].num<=7) c+=contdown(i,s.player[a]);
            if(s.player[a][i].num>=7) c+=contup(i,s.player[a]);
        }
        if(s.player[a][i].place==0){
            if(s.player[a][i].shape==4) j++;
            else u++;
        }
        if(s.player[a][i].place==2) f1+=(7-abs(7-s.player[a][i].num));
        f+=folded1(i,s.player[a],s.table);
    }
    //f+=sswr(2*s.folded[a]);
    v=Ee*e+Ec*c-Ef*f-Ej*j-Eu*u;
    return v;
}

float tree(int d,state& s,int dm,int r){
    int d1;
    if(d==0){
        float w=esti2(s,0)-0.5*esti2(s,1)-0.5*esti2(s,2);
        if(w>0) return 10000;
        else return w;
    }else{
        d1=d-1;
        int i,k,l=0;
        state s1;
        float maxv=-10000,maxl=-2;
        ext(s.table,s.player[0]);
        if(extn(s.player[0])!=0){
            k=extn1(s.player[0]);
            if(k==0) return esti2(s,0)-0.5*esti2(s,1)-0.5*esti2(s,2);
            else{
                float val[k];
                for(i=0;i<k;i++) val[i]=-10000000;
                for(i=0;i<18;i++){
                    s1=s;
                    if((s1.player[0][i].place==3||(s1.player[0][i].place==0&&s1.player[0][i].shape==4))&&s1.player[0][i].mark>=Pmin){
                        s1.player[0][i].place=1;
                        if(s1.player[0][i].shape==4) s1.folded[0]+=J;
                        ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                            ext(s1.table,s1.player[1]);
                            if(extn(s1.player[1])!=0){
                                evaluep1(s1.player[1]);
                                cplay(s1.player[1],s1.table,2,s1.folded[1]);
                            }
                            else {
                                evaluef(s1.player[1]);
                                cfold(s1.player[1],s1.folded[1]);
                            }
                            ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                        
                            ext(s1.table,s1.player[2]);
                            if(extn(s1.player[2])!=0){
                                evaluep1(s1.player[2]);
                                cplay(s1.player[2],s1.table,2,s1.folded[2]);
                            }
                            else {
                                evaluef(s1.player[2]);
                                cfold(s1.player[2],s1.folded[2]);
                            }
                            ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                        val[l]=tree(d1,s1,100,r);
                        l++;
                    }
                }
                for(i=0;i<k;i++){
                    if(val[i]>=maxv){
                        maxv=val[i];
                        if(d==dm) maxl=i;
                    }
                }
                if(d==dm){
                    int j=0;
                    for(i=0;i<18;i++){
                        if((s.player[0][i].place==3||(s.player[0][i].place==0&&s.player[0][i].shape==4))&&s.player[0][i].mark>=Pmin) j++;
                        if(j==maxl+1){
                            s.player[0][i].place=10;
                            break;
                        }
                    }
                }
            }
        }
        else {
            evaluef(s.player[0]);
            if(foldn(s.player[0])==0) return esti2(s,0)-0.5*esti2(s,1)-0.5*esti2(s,2);
            else{
                k=foldn(s.player[0]);
                float val[k];
                for(i=0;i<k;i++) val[i]=-10000000;
                for(i=0;i<18;i++){
                    s1=s;
                    if(s1.player[0][i].place==0&&s1.player[0][i].mark>=Fmin){
                        s1.player[0][i].place=2;
                        if(s1.player[0][i].shape==4) s1.folded[0]+=J;
                        else s1.folded[0]+=1;
                        ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                            ext(s1.table,s1.player[1]);
                            if(extn(s1.player[1])!=0){
                                evaluep1(s1.player[1]);
                                cplay(s1.player[1],s1.table,2,s1.folded[1]);
                            }
                            else {
                                evaluef(s1.player[1]);
                                cfold(s1.player[1],s1.folded[1]);
                            }
                            ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                        
                            ext(s1.table,s1.player[2]);
                            if(extn(s1.player[2])!=0){
                                evaluep1(s1.player[2]);
                                cplay(s1.player[2],s1.table,2,s1.folded[2]);
                            }
                            else {
                                evaluef(s1.player[2]);
                                cfold(s1.player[2],s1.folded[2]);
                            }
                            ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        
                        
                        val[l]=tree(d1,s1,100,r);
                        l++;
                    }
                }
                for(i=0;i<k;i++){
                    if(val[i]>=maxv){
                        maxv=val[i];
                        if(d==dm) {
                            maxl=i;
                        }
                    }
                }
                if(d==dm){
                    int j=0;
                    for(i=0;i<18;i++){
                        if(s.player[0][i].place==0&&s.player[0][i].mark>=Fmin) j++;
                        if(j==maxl+1){
                            s.player[0][i].place=10;
                            break;
                        }
                    }
                }
            }
        }
        return maxv;
    }
}

values tree1(int d,state& s,int dm,int r,int turn){
    int d1;
    state s1;
    int t1;
    if(d==0||turn==55){
        s1=s;
        for(t1=turn;t1<55;t1++){
            ext(s1.table,s1.player[r]);
            if(extn(s1.player[r])!=0) {evaluep1(s1.player[r]);cplay(s1.player[r],s1.table,t1,s1.folded[r]);}
            else{evaluef(s1.player[r]);cfold(s1.player[r],s1.folded[r]);}
            ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
            r=(r+1)%3;
        }
        values v;
        v.v[0]=-s1.folded[0]+0.5*(s1.folded[1]+s1.folded[2]);
        v.v[1]=-s1.folded[1]+0.5*(s1.folded[2]+s1.folded[0]);
        v.v[2]=-s1.folded[2]+0.5*(s1.folded[0]+s1.folded[1]);
        return v;
    }
    else{
        d1=d-1;
        t1=turn+1;
        int i,k,l=0,m;
        values maxv;
        float maxl=-2;
        maxv.v[r]=-100000;
        ext(s.table,s.player[r]);
        s1=s;
        if(extn(s1.player[r])!=0){
            evaluep1(s1.player[r]);
            k=extn1(s1.player[r])>0;
            m=k>0?k:1;
            vector<values> val(m,values());
            
            if(k==0) {
                cplay(s1.player[r],s1.table,2,s1.folded[r]);
                ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                val[0]=tree1(d1,s1,dmax,(r+1)%3,t1);
            }
            else{
                for(i=0;i<18;i++){
                    if((s1.player[r][i].place==3||(s1.player[0][i].place==0&&s1.player[0][i].shape==4))&&s1.player[r][i].mark>=Pmin){
                        s1.player[r][i].place=1;
                        if(s1.player[r][i].shape==4) s1.folded[r]+=J;
                        ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        val[l]=tree1(d1,s1,dmax,(r+1)%3,t1);
                        l++;
                    }
                }
            }
            for(i=0;i<m;i++){
                if(val[i].v[r]>=maxv.v[r]){
                    maxv=val[i];
                    if(d==dm) maxl=i;
                }
            }
            if(d==dm){
                int j=0;
                for(i=0;i<18;i++){
                    if((s.player[r][i].place==3||(s.player[r][i].place==0&&s.player[r][i].shape==4))&&s.player[r][i].mark>=Pmin) j++;
                    if(j==maxl+1){
                        s.player[r][i].place=10;
                        break;
                    }
                }
            }
        }
        else {
            evaluef(s1.player[r]);
            k=foldn(s1.player[r]);
            m=k>0?k:1;
            vector<values> val(m,values());
            
            if(foldn(s1.player[r])==0) {
                cfold(s1.player[r],s1.folded[r]);
                ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                val[0]=tree1(d1,s1,dmax,(r+1)%3,t1);
            }
            else{
                for(i=0;i<18;i++){
                    if(s1.player[r][i].place==0&&s1.player[r][i].mark>=Fmin){
                        s1.player[r][i].place=2;
                        if(s1.player[r][i].shape==4) s1.folded[r]+=J;
                        else s1.folded[r]+=1;
                        ctab(s1.player[0],s1.player[1],s1.player[2],s1.table);
                        val[l]=tree1(d1,s1,dmax,(r+1)%3,t1);
                        s1.player[r][i].place=0;
                        l++;
                    }
                }
            }
            for(i=0;i<m;i++){
                if(val[i].v[r]>=maxv.v[r]){
                    maxv=val[i];
                    if(d==dm) {
                        maxl=i;
                    }
                }
            }
            if(d==dm){
                int j=0;
                for(i=0;i<18;i++){
                    if(s.player[r][i].place==0&&s.player[r][i].mark>=Fmin) j++;
                    if(j==maxl+1){
                        s.player[r][i].place=10;
                        break;
                    }
                }
            }
        }
        return maxv;
    }
}
