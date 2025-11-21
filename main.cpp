#include <iostream>
#include <thread>
#include <syncstream>
#include <barrier>

using namespace std;

const int nt = 4;
barrier sync_point(nt);

void f( char name, int index ){
    osyncstream(cout) << "З набору " << name << " виконано дію " << index << '.' << '\n';
}

void fThread1(){
    f('a', 1); 
    f('a', 2);

    sync_point.arrive_and_wait();

    f('d', 1); 
    f('d', 2); 
    f('d', 3); 
    f('d', 4); 
    f('d', 5);

    sync_point.arrive_and_wait();

    for ( int i = 1; i <= 8; ++i ) 
        f('h', i);
}

void fThread2(){
    f('a', 3); 
    f('a', 4);

    sync_point.arrive_and_wait();

    f('d', 6); 
    f('d', 7); 
    f('d', 8);
    f('c', 1);

    sync_point.arrive_and_wait();

    f('h', 9);
    for ( int i = 1; i <= 7; ++i ) 
        f('g', i);
}

void fThread3(){
    f('a', 5); 
    f('a', 6);

    sync_point.arrive_and_wait();

    f('c', 2); 
    f('c', 3); 
    f('c', 4); 
    f('c', 5);

    sync_point.arrive_and_wait();

    for( int i = 1; i <= 7; ++i ) 
        f('e', i);
    f('f', 1);
}

void fThread4(){
    f('a', 7);

    sync_point.arrive_and_wait();

    f('b', 1); 
    f('b', 2); 
    f('b', 3); 
    f('b', 4);

    sync_point.arrive_and_wait();

    f('f', 2); 
    f('f', 3); 
    f('f', 4);
    for ( int i = 1; i <= 5; ++i ) 
        f('i', i);
}

int main(){
    system( "chcp 65001" );

    cout << "Обчислення розпочато." << '\n';

    {
        jthread t1( fThread1 );
        jthread t2( fThread2 );
        jthread t3( fThread3 );
        jthread t4( fThread4 );
    } 

    cout << "Обчислення завершено." << '\n';

    return 0;
}