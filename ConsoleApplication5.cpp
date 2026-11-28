#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<cstring>

using namespace std;

class Vehicul {
protected:
	const int id;
	char* marca;
	int anFabricatie;
	double kilometraj;
	static int nrVehicule;
	float* alimentari;
	int nrAlimentari;
public:
	Vehicul() :id(++nrVehicule) {
		this->marca = nullptr;
		this->anFabricatie = 0;
		this->kilometraj = 0;
		this->alimentari = nullptr;
		this->nrAlimentari = 0;
	}
	Vehicul(const char* marca, const int anFabricatie, const double kilometraj, const float* alimentari, const int nrAlimentari) :
		id(++nrVehicule) {
		this->marca = new char[strlen(marca) + 1];
		strcpy(this->marca, marca);
		this->anFabricatie = anFabricatie;
		this->kilometraj = kilometraj;
		this->nrAlimentari = nrAlimentari;
		this->alimentari = new float[nrAlimentari];
		for (int i = 0;i < nrAlimentari;i++) {
			this->alimentari[i] = alimentari[i];
		}
		}
	Vehicul(const Vehicul& v) : id(++nrVehicule) {
		if (v.marca != nullptr) {
			this->marca = new char[strlen(v.marca) + 1];
			strcpy(this->marca, v.marca);
		}
		else
			this->marca = nullptr;
		this->anFabricatie = v.anFabricatie;
		this->kilometraj = v.kilometraj;
		this->nrAlimentari = v.nrAlimentari;
		if (v.alimentari != nullptr) {
			this->alimentari = new float[v.nrAlimentari];
			for (int i = 0;i < v.nrAlimentari;i++) {
				this->alimentari[i] = v.alimentari[i];
			}
		}
		else
			this->alimentari = nullptr;

	}
	~Vehicul() {
		if (this->marca != nullptr)
			delete[]marca;
		if (this->alimentari!=nullptr)
			delete[]alimentari;
	}
	Vehicul& operator=(const Vehicul& v) {
		if (this->marca != nullptr) {
			delete[]marca;
			this->marca = nullptr;

		}
		if (v.marca != nullptr)
		{
			this->marca = new char[strlen(v.marca) + 1];
			strcpy(this->marca, v.marca);
		}
		else
			marca = nullptr;
		this->anFabricatie = v.anFabricatie;
		this->kilometraj = v.kilometraj;
		this->nrAlimentari = v.nrAlimentari;
		if (this->alimentari != nullptr) {
			delete[]alimentari;
			this->alimentari = nullptr;
		}
		if (v.alimentari != nullptr)
		{
			this->alimentari = new float[v.nrAlimentari];
			for (int i = 0;i < v.nrAlimentari;i++) {
				this->alimentari[i] = v.alimentari[i];
			}
		}
		else
			alimentari = nullptr;
		return *this;
	}
	int getanFabricatie() {
		return anFabricatie;
	}
	double getkilometraj() {
		return kilometraj;
	}
	int getnrAlimentari() {
		return nrAlimentari;
	}
	char* getmarca() {
		char* marca2 = new char[strlen(marca) + 1];
		strcpy(marca2, marca);
		return marca2;
	}
	float* getalimentari() {
		float* alimentari2 = new float[nrAlimentari];
		for (int i = 0;i < nrAlimentari;i++) {
			alimentari2[i] = alimentari[i];
		}
		return alimentari2;
	}
	void setanFabricatie(int a) {
		anFabricatie = a;
	}
	void setkilometraj(double a) {
		kilometraj = a;
	}
	void setnrAlimentari(int a) {
		nrAlimentari = a;
	}
	void setmarca(char* marca2) {
		if (marca != nullptr) delete[] marca;
		marca = new char[strlen(marca2) + 1];
		strcpy(marca, marca2);
	}
	void setalimentari(float* alimentari2, int nrAlimentari2) {
		setnrAlimentari(nrAlimentari2);
		if (alimentari != nullptr) delete[] alimentari;

		alimentari = new float[nrAlimentari2];
		for (int i = 0;i < nrAlimentari2;i++) {
			alimentari[i] = alimentari2[i];
		}
	}

	static int getnrVehicule() {
		return nrVehicule;
	}

	void operator+=(double a) {
		this->kilometraj += a;
	}
	bool operator<(const Vehicul& v) {
		if (this->kilometraj < v.kilometraj) return true;
		else return false;
	}
	friend istream& operator>>(istream& is, Vehicul& v);

	friend ostream& operator<<(ostream& os, Vehicul& v);
	double calculeazacostintretinere() {
		return kilometraj * 0.15;
   }


};

istream& operator>>(istream& is, Vehicul& v) {
	cout << "marca este: " << endl;
	if (v.marca != nullptr) delete[] v.marca;
	char buf[30];
	is >> buf;
	v.marca = new char[strlen(buf) + 1];
	strcpy(v.marca, buf);
	cout << "anul de fabricatie este: " << endl;
	is >> v.anFabricatie;
	cout << "kilometrajul este: " << endl;
	is >> v.kilometraj;
	cout << "numar de alimentari este: " << endl;
	is >> v.nrAlimentari;
	if (v.alimentari != nullptr) delete[] v.alimentari;
	v.alimentari = new float[v.nrAlimentari];
	for (int i = 0;i < v.nrAlimentari;i++) {
		cout << "alimentarea " << i << ": " << endl;
		is >> v.alimentari[i];
	}
	return is;
}

ostream& operator<<(ostream& os, Vehicul& v) {
	cout << "marca este: ";
	if (v.marca == nullptr)
		os << "numele nu exista" << endl;
	else
		os << v.marca << endl;
	os << "anul de fabricatie este: " << v.anFabricatie << endl;
	os << "kilometrajul este: " << v.kilometraj << endl;
	os << "numar de alimentari este: " << v.nrAlimentari << endl;
	if (v.alimentari == nullptr)
		os << "nu are alimentari facute";
	else
		for (int i = 0;i < v.nrAlimentari;i++) {
			os << "alimentarea " << i << ": " << v.alimentari[i] << endl;
		}
	os << endl;
	return os;
}


class Camion:public Vehicul {
private:
	double capacitate;
	int nrAxe;
public:
	Camion() :Vehicul() {
		this->capacitate = 0;
		this->nrAxe = 0;
	}
	Camion(char*marca,int anFabricatie,double kilometraj,float*alimentari,int nrAlimentari,double capacitate, int nrAxe) :
		Vehicul(marca, anFabricatie, kilometraj, alimentari, nrAlimentari) {
		this->capacitate = capacitate;
		this->nrAxe = nrAxe;
	}
	Camion(const Camion& c) :Vehicul(c) {
		this->capacitate = c.capacitate;
		this->nrAxe = c.nrAxe;
	}
	~Camion() {

	}

	Camion& operator=(const Camion& c) {
		Vehicul::operator=(c);
		this->capacitate = c.capacitate;
		this->nrAxe = c.nrAxe;
		return *this;
	}

	friend istream& operator>>(istream& is, Camion& c);
	friend ostream& operator<<(ostream& os, Camion& c);

	double calculeazacostintretinere() {
		return Vehicul::calculeazacostintretinere() + capacitate * 120 + nrAxe * 50;
	}
};

istream& operator>>(istream& is, Camion& c) {
	is >> (Vehicul&)c;
	cout << "capacitatea este: " << endl;
	is >> c.capacitate;
	cout << "nr axe este: " << endl;
	is >> c.nrAxe;
	return is;
}

ostream& operator<<(ostream& os, Camion& c) {
	os << (Vehicul&)c;
	os << "capacitatea este: " << c.capacitate << endl;
	os << "nr axe este: " << c.nrAxe << endl;
	os << endl;
	return os;
}

int Vehicul::nrVehicule = 0;

int main() {

	Vehicul v1;
	cout << v1;
	char* marca = new char[strlen("Dacia") + 1];
	strcpy(marca, "Dacia");
	float* alimentari = new float[2] {45, 50};
	Vehicul v2(marca, 1200, 20, alimentari, 2);
	cout << v2;
	Vehicul v3 = v1;
	cout << v3;
	v1 = v2;
	cout << v1;
	//Vehicul v4;
	//cin >> v4;
	//cout << v4;

	Camion c1;
	cin >> c1;
	cout << c1;

	delete[] marca;
	delete[] alimentari;


}