#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class FileWorker{
    protected:
    char* filename;
    fstream file;

    public:
    FileWorker(const char* name){
        filename = new char[strlen(name) + 1];
        strcpy(filename, name);
    }

    virtual ~FileWorker(){
        if(file.is_open()){
            file.close();
        }
        delete[] filename;
    }

    char* getFilename() const{
        return filename;
    }

    virtual bool openFile(ios::openmode mode) = 0;
    virtual void writeData(const char* text) = 0;
    virtual void readData() = 0;

    void closeFile(){
        if(file.is_open()){
            file.close();
        }
    }
};


class TextFile : public FileWorker{
    public:
    TextFile(const char* name) : FileWorker(name){
    }

    bool openFile(ios::openmode mode){
        file.open(filename, mode);
        if(!file.is_open()){
            cout << "Ne vdalosia vidkryty fail " << filename << endl;
            return false;
        }
        return true;
    }

    void writeData(const char* text){
        if(!file.is_open()){
            cout << "Fail ne vidkrytyi" << endl;
            return;
        }
        file << text << endl;
    }

    void readData(){
        if(!file.is_open()){
            cout << "Fail ne vidkrytyi" << endl;
            return;
        }
        char line[200];
        while(file.getline(line, 200)){
            cout << line << endl;
        }
    }
};


class NumberedTextFile : public FileWorker{
    private:
    int counter;

    public:
    NumberedTextFile(const char* name) : FileWorker(name){
        counter = 0;
    }

    bool openFile(ios::openmode mode){
        file.open(filename, mode);
        if(!file.is_open()){
            cout << "Ne vdalosia vidkryty fail " << filename << endl;
            return false;
        }
        counter = 0;
        return true;
    }

    void writeData(const char* text){
        if(!file.is_open()){
            cout << "Fail ne vidkrytyi" << endl;
            return;
        }
        counter++;
        file << counter << ". " << text << endl;
    }

    void readData(){
        if(!file.is_open()){
            cout << "Fail ne vidkrytyi" << endl;
            return;
        }
        char line[200];
        while(file.getline(line, 200)){
            cout << "| " << line << endl;
        }
    }
};


void demo(FileWorker* f, const char* a, const char* b, const char* c){
    cout << "Fail: " << f->getFilename() << endl;
    if(!f->openFile(ios::out)){
        return;
    }
    f->writeData(a);
    f->writeData(b);
    f->writeData(c);
    f->closeFile();

    cout << "Vmist failu:" << endl;
    if(!f->openFile(ios::in)){
        return;
    }
    f->readData();
    f->closeFile();
    cout << endl;
}


int main(){
    TextFile tf("lab5_text.txt");
    NumberedTextFile nf("lab5_numbered.txt");

    cout << "-- Komplekt danykh 1 --" << endl;
    demo(&tf, "Pershyi riadok", "Drugyi riadok", "Tretii riadok");

    cout << "-- Komplekt danykh 2 --" << endl;
    demo(&nf, "Kovalenko 22", "Melnyk 45", "Shevchenko 38");
}