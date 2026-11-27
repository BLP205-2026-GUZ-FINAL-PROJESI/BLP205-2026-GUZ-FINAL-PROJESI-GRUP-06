#include <iostream>
#include <string>
using namespace std;

struct Kitap {
    int id;
    string ad;
    string yazar;
    int sayfaSayisi;
    Kitap* next;
    Kitap* prev;