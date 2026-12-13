#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<cstring>
#include<fstream>

using namespace std;

enum tipparticular {rural,diaspora,minoritati,nu};

class Student{
    int id;
    char gen;
    float medie;
    bool esteolimpic;
    tipparticular tip;
    int credite[10];
    int nrcredite;
    int*note;
    int nrnote;
    string nume;
    char prenume[100];
    char*facultate;

    public:

    Student(int id,char gen,float medie,bool esteolimpic,tipparticular tip,int*credite,int nrcredite,
    int*note,int nrnote,string nume,char*prenume,char*facultate){
        this->id=id;
        this->gen=gen;
        this->medie=medie;
        this->esteolimpic=esteolimpic;
        this->tip=tip;
        this->nrcredite=nrcredite;
        for(int i=0;i<this->nrcredite;i++){
            this->credite[i]=credite[i];
        }
        this->nrnote=nrnote;
        this->note=new int[nrnote];
        for(int i=0;i<this->nrnote;i++){
            this->note[i]=note[i];
        }
        this->nume=nume;
        strcpy(this->prenume,prenume);
        this->facultate=new char[strlen(facultate)+1];
        strcpy(this->facultate,facultate);
    }

    friend ostream& operator<<(ostream&out,Student&s);
    friend istream& operator>>(istream&in,Student&s);

    void scriestudent(ofstream& fisierBinar){
        fisierBinar.write((char*)&this->id,sizeof(int));
        fisierBinar.write((char*)&this->gen,sizeof(char));
        fisierBinar.write((char*)&this->medie,sizeof(float));
        fisierBinar.write((char*)&this->tip,sizeof(tipparticular));
        fisierBinar.write((char*)&this->esteolimpic,sizeof(bool));
        fisierBinar.write((char*)&this->nrcredite,sizeof(int));
        for(int i=0;i<this->nrcredite;i++){
            fisierBinar.write((char*)&this->credite[i],sizeof(int));
        }
        fisierBinar.write((char*)&this->nrnote,sizeof(int));
        for(int i=0;i<this->nrnote;i++){
            fisierBinar.write((char*)&this->note[i],sizeof(int));
        }
        int nrCaractere=this->nume.size()+1;
        fisierBinar.write((char*)&nrCaractere,sizeof(int));
        fisierBinar.write((char*)&this->nume,nrCaractere*sizeof(char));
        int nrCaractere2=strlen(this->facultate)+1;
        fisierBinar.write((char*)&nrCaractere2,sizeof(int));
        for(int i=0;i<nrCaractere2;i++){
            fisierBinar.write((char*)&this->facultate[i],sizeof(char));
        }
    }





};

ostream& operator<<(ostream&out,Student&s){
    out<<endl<<s.id<<" | "<<s.nume<<" | "<<s.prenume<<" | "<<s.facultate;
    out<<endl<<"este olimpic: "<<s.esteolimpic;
    out<<endl<<"este tip particular: "<<s.tip;
    out<<endl<<"Note: ";
    for(int i=0;i<s.nrnote;i++){
        out<<s.note[i]<<" ";
    }
    return out;
}

int main()
{
    int crediteinitiale[]={4,4,6,2};
    int nrcredite=4;
    int noteinitiale[]={9,9,10};
    int nrnote=3;

    Student s1(1,'M',9.75,false,tipparticular::nu,crediteinitiale,nrcredite,
    noteinitiale,nrnote,"Gigel","Ionescu","CSIE");
    cout<<s1;

    ofstream raport("fisier.txt",ios::out);
    raport<<s1;


    ofstream binar("binar.dat",ios::out|ios::binary);
   s1.scriestudent(binar);
   binar.close();



}
