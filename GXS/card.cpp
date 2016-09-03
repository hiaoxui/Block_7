//
//  card.cpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#include "card.hpp"

//marks = new int[64];

void card::outp()
{
        switch(shape){
            case 0:cout<<"S";break;
            case 1:cout<<"H";break;
            case 2:cout<<"D";break;
            case 3:cout<<"C";break;
            case 4:if(no==52)cout<<"joker "<<" ";
            else cout<<"JOKER "<<" ";break;
            default:cout<<"error";
        }
        if(shape!=4){
            switch(num){
                case 10:cout<<num<<"  ";break;
                case 11:cout<<"J   ";break;
                case 12:cout<<"Q   ";break;
                case 13:cout<<"K   ";break;
                case 1:cout<<"A   ";break;
                default:cout<<num<<"   ";
            }
        }
}

int power2(int a){
    int i=1;
    for(int j=0;j<a;j++) i*=2;
    return i;
}