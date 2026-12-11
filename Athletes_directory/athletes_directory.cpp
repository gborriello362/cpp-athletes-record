#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <ctype.h>
#include <cctype>
#include <cmath>
using namespace std;



//CONSTANT
const char SPECIALITA[] = {'S','D','G'};
//CLASSES
class Atleta{
    protected:
        string name;
        string nation;
        int id;
        char type;
    public:
        Atleta(){
            this->name = "";
            this->nation = "";
            this->id = 0;
            this->type = 'A';
        }
        Atleta(string name, string nation,int id){
            this->name = name;
            this->nation = nation;
            this->id = id;
            this->type = 'A';
        }

        void setName(string name){this->name = name;}
        void setNation(string nation){this->nation = nation;}
        void setId(int id){this->id = id;}

        string getName(){return this->name;}
        string getNation(){return this->nation;}
        int getId(){return this->id;}
        char getType(){return this->type;}

        virtual float getMedia() { return 0; }
        virtual void print(){
            cout << setw(3) << this->id << setw(12) << this->name << setw(12) << this->nation ;
        }
        virtual void printFile(ofstream &file){
            file << setw(3) << this->id << setw(12) << this->name << setw(12) << this->nation ;
        }

};

class Sciatore : public Atleta{
    protected:
        char specialita;
        float tempo_manche;
    public:
        Sciatore() : Atleta(){
            this->specialita = ' ';
            this->tempo_manche = 0.0;

        }
        Sciatore(string name, string nation,int id,float tempo_manche, char specialita) : Atleta(name,nation,id){
            this->specialita = specialita;
            this->tempo_manche = tempo_manche;
            this->type = 'S';
        }

        void setSpecialita(char specialita){this->specialita = specialita;}
        void setTempo_manche(float tempo_manche){this->tempo_manche = tempo_manche;}

        char getSpecialita(){return this->specialita;}
        float getTempo_manche(){return this->tempo_manche;}

        virtual void print(){
            Atleta :: print();
            cout << setw(2) << this->specialita << setw(7) << this->tempo_manche << endl;
        }
        virtual void printFile(ofstream &file){
            Atleta :: printFile(file);
            file << setw(2) << this->specialita << setw(7) << this->tempo_manche << endl;
        }
};



class Pattinatore : public Atleta{
    protected:
        string nome_partner;
        int punteggio_artistico[3];
    public:
        Pattinatore() : Atleta(){
            this->nome_partner = "";
            for(int i = 0; i < 3;i++) this->punteggio_artistico[i] = 0;
        }
        Pattinatore(string name, string nation,int id,string nome_partner, int punteggio_artistico[]) : Atleta(name,nation,id){
            this->nome_partner = nome_partner;
            for(int i = 0;i < 3;i++) this->punteggio_artistico[i] = punteggio_artistico[i];
            this->type = 'P';
        }

        void setNome_partner(string nome_partner){this->nome_partner = nome_partner;}
        void setPunteggio_artistico(int punteggio_artistico[]){for(int i = 0;i < 3;i++) this->punteggio_artistico[i] = punteggio_artistico[i];}

        string getNome_partner(){return this->nome_partner;}
        int getPunteggio_artistico(int i){return this->punteggio_artistico[i];}

        float getMedia(){
            float somma = 0;
            int conta = 0;
            for(int i = 0; i < 3;i++){
                conta++;    
                somma += punteggio_artistico[i];

            }
            return somma/conta;
        }

        virtual void print(){
            Atleta :: print();
            cout << setw(20) << this->nome_partner << setw(3) << this->punteggio_artistico[0] << setw(3) << this->punteggio_artistico[1] << setw(3) << this->punteggio_artistico[2]  << setw(7) << fixed << setprecision(2) << (this->getMedia()/3) << endl;
        }
        virtual void printFile(ofstream &file){
            Atleta :: printFile(file);
            file << setw(20) << this->nome_partner << setw(3) << this->punteggio_artistico[0] << setw(3) << this->punteggio_artistico[1] << setw(3) << this->punteggio_artistico[2] << setw(7) << fixed << setprecision(2) << (this->getMedia()/3) << endl;
        }
};
//PROTOTYPE
void header();
void printOnFile(ofstream &file,Atleta *atleti[],int dim);
void atletaNazione(Atleta *atleti[],int dim);
string lower(string stringa);
void swapp(Atleta *atleti[], int dim);
void medie(Atleta *atleti[], int dim);
void inserisciSpostando(Atleta *atleti[], int &dim,string NAMES[]);
//MAIN PROGRAM

int main(){
    system("cls");
    srand(time(NULL));
    string nomeFile;
    int dim;
    float numero;
    bool fileValido = false;
    ifstream dimension;
    
// DIMENSION 
    while (!fileValido) {
        cout << "Inserisci il nome del file: ";
        cin >> nomeFile;
        nomeFile += ".txt";
        dimension.open(nomeFile);

        if (!dimension.is_open()) {
            cout << "Errore: Impossibile aprire il file\n";
        } else {
            if (dimension >> numero && int(numero) == numero && numero != 0){
                cout << "numero: " << numero << endl;
                fileValido = true; 
                dim = numero;
            } else {
                cout << "Errore" << endl;
            }
            
        }
        dimension.close(); 
    }
    int DIM = 10;
    // SETTIAMO NATIONS
    string NATIONS[DIM];
    ifstream nation;
    int contatore = 0;
    nation.open("nazioni.txt");
    if(nation.is_open()){
        while(contatore != dim && !nation.eof()){
            nation >> NATIONS[contatore];
            contatore++;
        }
    }else
        cerr << "Bad connection";
    nation.close();
// SETTIAMO NAMES
    string NAMES[DIM];
    ifstream name;
    contatore = 0;
    name.open("nomi.txt");
    if(name.is_open()){
        while(contatore != dim && !name.eof()){
            name >> NAMES[contatore];
            contatore++;
        }
    }else
        cerr << "Bad connection";
    name.close();

    //for(int i = 0; i < dim; i++){
    //    cout << NAMES[i] << endl;
    //}
    //for(int i = 0; i < dim; i++){
    //    cout << NATIONS[i] << endl;
    //}

// SETTIAMO ARRAY DINAMICO DI ATLETI
    Atleta **atleti = new Atleta *[dim];
    for(int i = 0; i < dim;i++){
        int grades[3];
        for(int i = 0; i < 3;i++)
            grades[i] = rand()%(10 - 1 + 1) + 1;
        switch(rand()%(2)){
            case 0:
                atleti[i] = new Sciatore(NAMES[rand()%dim],NATIONS[rand()%dim],i,(rand()%(1800 - 400 + 1) + 400)/10.00,SPECIALITA[rand()%(sizeof(SPECIALITA)/sizeof(SPECIALITA[0]))]);
            break;
            case 1:
                atleti[i] = new Pattinatore(NAMES[rand()%dim],NATIONS[rand()%dim],i,NAMES[rand()%dim],grades);
            break;
        }
    }

// PRINTIAMO NEL FILE
    ofstream output;
    output.open("output.txt" , ios::app);
    if(output.is_open()){
        printOnFile(output,atleti,dim);
    }else
        cerr << "Bad connection";
    output.close();
    header();
    for(int i = 0;i < dim;i++){
        atleti[i]->print();
    }

    //FUNZIONI
    atletaNazione(atleti, dim);
    cout << endl << endl;
    swapp(atleti,dim);
    cout << endl << endl;
    medie(atleti,dim);
    cout << endl << endl;
    cout << endl << endl;
    inserisciSpostando(atleti,dim,NAMES);
}

//FUNCTIONS

void header(){
    cout << setw(3) << "ID" << setw(12) << "NAME" << setw(12) << "NATION" << setw(2) << "S" << setw(7) << "TMP" << setw(10) << "NAMEP" << setw(7) << "GR" << setw(10) << "MEDIA" << endl;
    cout << "+--+-----------+-----------+-+--+---+---------+---------+" << endl;
}
//PRINT ON FILE
void printOnFile(ofstream &file,Atleta *atleti[],int dim){
    file << setw(3) << "ID" << setw(12) << "NAME" << setw(12) << "NATION" << setw(2) << "S" << setw(7) << "TMP" << setw(20) << "NAMEP" << setw(10) << "GR" << setw(8) << "MEDIA" << endl;
    file << "+--+-----------+-----------+-+--+---+---------+---------+" << endl;
    for(int i = 0; i < dim;i++){
        atleti[i]->printFile(file);
    }
    file << "+--+-----------+-----------+-+--+---+---------+---------+" << endl;
}

void atletaNazione(Atleta *atleti[],int dim){
    int contatore = 0;
    string nazione;
    cout << "Inserisci una nazione di cui vuoi visualizzare gli atleti: ";       cin >> nazione;
    cout << endl;
    for(int i = 0; i < dim;i++){
        if(lower(atleti[i]->getNation()) == lower(nazione)){
            atleti[i]->print();
            contatore++;
        }
    }
    if(contatore == 0){
        cout << "Non ci sono atleti di quella nazione " << endl;
    }
}

string lower(string stringa){
    for(int i = 0; i < stringa.length();i++){
        stringa[i] = tolower(stringa[i]);
    }
    return stringa;
}


//Swappare due elementi scelti dall'utenti

void swapp(Atleta *atleti[], int dim){
    int index1;
    do{
        cout << "Enter index1 (0 - " << dim - 1 << "): ";       cin >> index1;
    }while(index1 < 0 || index1 > dim-1);
    int index2;
    do{
        cout << "Enter index2 (0 - " << dim-1 << "): ";       cin >> index2;
    }while(index2 < 0 || index2 > dim-1);

    swap(atleti[index1],atleti[index2]);
    header();
    for(int i = 0; i < dim;i++){
        atleti[i]->print();
    }

}

//Fare la media dei voti 

void medie(Atleta *atleti[], int dim){
    int contatore = 0;
    float somma = 0;
    float media;
    for(int i = 0;i < dim;i++){
        if(atleti[i]->getType() == 'P'){
            somma += atleti[i]->getMedia();
            contatore++;
        }
    }
    if(contatore == 0){
        cout << "Nessun pattinatore";
    }else{
        media = somma/(contatore*3);
        cout << "La media dei voti dei pattinatori e' di " << media << endl; 
    }

    //Fare la media dei voti e vedere il più vicino alla media

    int migliore;
    float differenza;
    for(int i = 0;i < dim;i++){
        if(atleti[i]->getType() == 'P'){
            migliore = atleti[i]->getId();
            differenza = abs(media - (atleti[i]->getMedia()/3));
            break;
        }
    }
    for(int i = 0;i < dim;i++){
        if(atleti[i]->getType() == 'P'){
            if(abs(media - (atleti[i]->getMedia()/3)) < differenza)
            migliore = atleti[i]->getId();
            differenza = abs(media - (atleti[i]->getMedia()/3));
        }
    }
    cout << "La persona piu' vicina alla media e': ";
    atleti[migliore]->print();
}

// INSERIMENTO UTENTE

void inserisciSpostando(Atleta *atleti[], int &dim,string NAMES[]){
    int pos;
    do{
        cout << "Inserisci la posizione (da 0 a " << dim << "): ";
        cin >> pos;
        if (pos < 0 || pos > dim) {
            cout << "Posizione non disponibile" << endl;
        }
    }while(pos < 0 || pos > dim);

    Atleta **nuovoArray = new Atleta *[dim + 1];

    for (int i = 0; i < pos; i++) {
        nuovoArray[i] = atleti[i];
    }
    char tipo;
    cout << "Che atleta vuoi inserire? (S/P): ";
    cin >> tipo;
    tipo = toupper(tipo);
    if (tipo == 'S') {
        nuovoArray[pos] = new Sciatore("Giuseppe", "Italia", pos,(rand()%(1800 - 400 + 1) + 400)/10.00, SPECIALITA[rand()%(sizeof(SPECIALITA)/sizeof(SPECIALITA[0]))]);
    } else {
        int grades[3];
        for(int i = 0; i < 3;i++){
            grades[i] = rand()%(10 - 1 + 1) + 1;
        }
        nuovoArray[pos] = new Pattinatore("Giuseppe","Italia", pos, NAMES[rand()%dim], grades);
    }

    for (int i = pos; i < dim; i++) {
        nuovoArray[i + 1] = atleti[i];
    }

    atleti = nuovoArray; 
    dim++; 

    for(int i = 0; i < dim;i++){
        nuovoArray[i]->print();
    }
}
