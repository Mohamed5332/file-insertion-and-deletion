#include <iostream>
#include <algorithm> // std::find
#include<fstream>
#include<vector>
#include<cstdio>
using namespace std;
bool isExist(string filename, int id)
{
    int CopyId;
    string name;
    double grades;
    ifstream input_in(filename);
    while (input_in >> CopyId >> name >> grades)
    {
        if (CopyId == id) {
            return true;
        }

    }
    return false;
    

}

void insert_record(ofstream *output)
{    
    output->open("grades.txt", ios::app);
    int id; 
    string name; 
    double grade;
    while (cin >> id >> name >> grade) 
    {
        if (!isExist("grades.txt", id))
        {
            *output << id << "   " << name << "   " << grade << endl;
        }
        else 
        {
            output->close();
            throw invalid_argument("This id is alreay exit in the file");
        }
         
    }
    output->close();
}
void clear_file(string filename) 
{
    ofstream output(filename, ios::trunc);
    output.close();
}

void delete_record(string filename , int id)
{
    int CopyId; 
    string name; 
    double grade;
    ofstream output("temp.txt" , ios::trunc);
    ifstream input(filename); 
    while (input >> CopyId >> name >> grade) 
    {
        if (CopyId == id) 
        {
            continue;
        }
        else 
        {
            output << CopyId << "   " << name << "   " << grade << endl; 
        }
    }
    input.close();
    output.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

}

int main()
{    
    ifstream input("grades.txt");
    ofstream output;
    int id;
    string name;
    double grade;
    string op;
    cout << "insert of delete : ";
    cin >> op; 
    if (op == "insert") {
        try {
            if (!input.good())
            {
                cout << "Enter your first records or use ctrl + z for exit" << endl;
                insert_record(&output);
            }
            else
            {
                cout << "Enter the records you want : " << endl;
                insert_record(&output);
            }
        }
        catch (exception& ex) {
            cout << ex.what() << endl;
        }
    }
    else if (op == "delete") 
    {
        input.close();
        delete_record("grades.txt", 3);
    }

}

