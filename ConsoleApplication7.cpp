#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<string>

using namespace std;

class Abonament {
protected:

	const int idAbonament;
	char* numeMembru;
	double pretBaza;
	int nrIntrari;
	float* minuteAntrenament;
	static int totalAbonamente;

public:

	Abonament() :idAbonament(++totalAbonamente){
		this->numeMembru = nullptr;
		this->pretBaza = 0;
		this ->nrIntrari = 0;
		this->minuteAntrenament = nullptr;
	}

	Abonament(char* numeMembru, double pretBaza, int nrIntrari, float* minuteAntrenament) :idAbonament(++totalAbonamente) {
		this->numeMembru = new char[strlen(numeMembru) + 1];
		strcpy(this->numeMembru, numeMembru);
		this->pretBaza = pretBaza;
		this->nrIntrari = nrIntrari;
		this->minuteAntrenament = new float[nrIntrari];
		for (int i = 0;i < nrIntrari;i++) {
			this->minuteAntrenament[i] = minuteAntrenament[i];
		}
	}

	Abonament(const Abonament& a):idAbonament(++totalAbonamente) {
		if (a.numeMembru != nullptr) {
			this->numeMembru = new char[strlen(a.numeMembru) + 1];
			strcpy(this->numeMembru, a.numeMembru);
		}
		else
			this->numeMembru = nullptr;
		this->pretBaza = a.pretBaza;
		this-> nrIntrari = a.nrIntrari;
		if (a.minuteAntrenament != nullptr) {
			this->minuteAntrenament = new float[a.nrIntrari];
			for (int i = 0;i < a.nrIntrari;i++) {
				this->minuteAntrenament[i] = a.minuteAntrenament[i];
			}
		}
		else
			this->minuteAntrenament = nullptr;
	}

	~Abonament() {
		if (this->numeMembru != nullptr)
			delete[]numeMembru;
		if (this->minuteAntrenament != nullptr)
			delete[]minuteAntrenament;
	}

	Abonament& operator=(const Abonament& a) {
		if (this->numeMembru != nullptr) {
			delete[] numeMembru;
			this->numeMembru = nullptr;
		}
		if (a.numeMembru != nullptr) {
			this->numeMembru = new char[strlen(a.numeMembru) + 1];
			strcpy(this->numeMembru, a.numeMembru);
		}
		else
			this->numeMembru = nullptr;
		this->pretBaza = a.pretBaza;
		this->nrIntrari = a.nrIntrari;
		if (this->minuteAntrenament != nullptr) {
			delete[]minuteAntrenament;
			this->minuteAntrenament = nullptr;
		}
		if (a.minuteAntrenament != nullptr) {
			this->minuteAntrenament = new float[a.nrIntrari];
			for (int i = 0;i < a.nrIntrari;i++) {
				this->minuteAntrenament[i] = a.minuteAntrenament[i];
			}
		}
		else
			this->minuteAntrenament = nullptr;
		return *this;
	}

	void operator+=(double a) {
		 this->pretBaza += a;
	}

	Abonament& operator+(double a) {
		Abonament aux = *this;
		aux.pretBaza = this->pretBaza + a;
		return aux;
	}

	Abonament& operator+(const Abonament& a) {
		Abonament aux = *this;
		aux.pretBaza = this->pretBaza + a.pretBaza;
		return aux;
	}

	Abonament& operator++(int a) {
		Abonament aux = *this;
		this->pretBaza++;
		return aux;
	}

	Abonament& operator++() {
		 this->pretBaza++;
		 return *this;
	}

	operator int() {
		return this->pretBaza;
	}

	bool operator!() {
		return this->pretBaza > 0;

	}

	bool operator!=(double a) {
		return this->pretBaza = a;
	}

	double getpretBaza() {
		return this->pretBaza;
	}

	int getnrIntrari() {
		return this->nrIntrari;
	}

	char* getnumeMembru() {
		char* numeMembru2 = new char[strlen(numeMembru) + 1];
		strcpy(numeMembru2, numeMembru);
		return numeMembru2;
	}

	float* getminuteAntrenament() {
		float* minuteAntrenament2 = new float[nrIntrari];
		for (int i = 0;i < nrIntrari;i++) {
			minuteAntrenament2[i] = minuteAntrenament[i];
		}
		return minuteAntrenament2;
	}

	void setpretBaza(double a) {
		this->pretBaza = a;
	}

	void setnrIntrari(int a) {
		this->nrIntrari = a;
	}

	void setnumeMembru(char* nume) {
		if (this->numeMembru != nullptr) delete[]numeMembru;
		this->numeMembru = new char[strlen(nume) + 1];
		strcpy(this->numeMembru, nume);
	}

	void setminuteIntrari(float* min, int nr) {
		setnrIntrari(nr);
		if (this->minuteAntrenament != nullptr) delete[]minuteAntrenament;
		this->minuteAntrenament = new float[nr];
		for (int i = 0;i < nr;i++) {
			this->minuteAntrenament[i] = min[i];
		}
	}

	friend istream& operator>>(istream& is, Abonament& a);

	friend ostream& operator<<(ostream& os, Abonament& a);
	



};

istream& operator>>(istream& is, Abonament& a) {
	cout << "nume membru este: ";
	char buf[30];
	is >> buf;
	if (a.numeMembru != nullptr) delete[]a.numeMembru;
	a.numeMembru = new char[strlen(buf) + 1];
	strcpy(a.numeMembru, buf);
	cout << "pret baza este: ";
	is >> a.pretBaza;
	cout << "nr intrari este: ";
	is >> a.nrIntrari;
	cout << "minutele la antremanet sunt: ";
	if (a.minuteAntrenament != nullptr)delete[]a.minuteAntrenament;
	a.minuteAntrenament = new float[a.nrIntrari];
	for (int i = 0;i < a.nrIntrari;i++) {
		is >> a.minuteAntrenament[i];
	}
	return is;
}

ostream& operator<<(ostream& os, Abonament& a) {
	os << "abonamentul "<<a.totalAbonamente<<endl;
	if (a.numeMembru == nullptr) os << "nu exista nume"<<endl;
	else os << "numele este: "<< a.numeMembru << endl;
	os << "pretul de baza este: " << a.pretBaza<<endl;
	os << "nr intrari este: " << a.nrIntrari<<endl;
	if (a.minuteAntrenament == nullptr) os << "nu exista intrari"<<endl;
	else 
		for (int i = 0;i < a.nrIntrari;i++) {
			os << "intrarea " << i << " are " << a.minuteAntrenament[i] << " minute " << endl;
		}
	return os;
}


int Abonament::totalAbonamente = 0;

int main() {

	Abonament a1;
	cout << a1;
	char* nume = new char[strlen("ion") + 1];
	strcpy(nume, "ion");
	float* minute = new float[2] {2, 4};
	Abonament a2(nume, 23, 2, minute);
	cout << a2;
	a2 += 400;
	cout << a2;
	if (!a2)cout << "pretul nu e nul";
	if (a2!=200.0)cout << "nu este egal";

	

}
