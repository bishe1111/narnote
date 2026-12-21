#include <unistd.h>
#include <iostream>
#include <deque>
#include <string>
#include <fstream>

using namespace std;

void loadnotes(deque<string>& notes) {
    ifstream in("zakhire.txt");
    if (!in.is_open()) {
        cerr << "could not open " << "zakhire.txt"
             << " (starting empty)\n";
        return;
    }
    string line;
    while (getline(in, line)) {
        notes.push_back(line);
    }
    in.close();
}

void savenotes(const deque<string>& notes) {
    ofstream out("zakhire.txt", ios::trunc);
    if (!out.is_open()) {
        cerr << "error" << "zakhire.txt" << " for writing!\n";
        return;
    }
    for (const string& note : notes) {
        out << note << "\n";
    }
    out.close();
}

void findnotes(const deque<string>& notes, const string& keyword){
    bool found = false;
    for(size_t i = 0; i < notes.size(); i++){
        if(notes[i].find(keyword) != string::npos){
        cout << "i find this peak in:\n" << notes[i + 1] << "\n" << "note!\n";
        found = true;
        }
        else if(!found){
        cout << "i cant find your peak.\n";
        }
    }
}

int main()
{
    const char* file = "zakhire.txt";

    if (access(file, F_OK) == 0) {

    } else {
        ofstream out(file);
        out.close();
    }
    cout << "wellcome to narnote\n";
    cout << "rd to read, mk to write note,ex to exit,ed to edit, fd to search\n";
    deque<string> notes;
    loadnotes(notes);
    while(1 == 1){
        string dastur;
        cin >> dastur;
        string ex = "ex";
        string rd = "rd";
        string mk = "mk";
        string ed = "ed";
        string fd = "fd";

        if(dastur == ex){
            savenotes(notes);
            break;
        }
        else if(dastur == mk){
            cout << "write your note,then press enter\n";
            string matn;
            cin.ignore();
            getline(cin, matn);
            notes.push_back(matn);
            cout << "what do you want to do? mk or ed or rd or fd?\n";
        }
        else if(dastur == rd){

            cout << "type your wanted note number,then press enter\n";
            int x;
            cin >> x;
            int sznt;
            sznt= notes.size();
            if(notes.empty()){
                cout << "first write note , then read notes!\n";
                continue;
            }
            else if(x <= 0){
                cout << "enter num larger than 0\n";
                continue;
            }
            else if(x > sznt){
                cout << "enter a num,that should be in your range of notes numbers.\n";
                continue;
            }
            else{
                cout << "your wanted note:\n" << notes[x - 1]<<"\n";
                cout << "what do you want to do? mk or ed or rd or fd?\n";
            }
        }
        else if(dastur == ed){
            cout << "type your your wanted note number then press enter\n";
            int x;
            cin >> x;
            int sznt= notes.size();
            if(notes.empty()){
                cout << "first write note , then edit notes!\n";
                continue;
            }
            else if(x <= 0){
                cout << "enter num larger than 0\n";
                continue;
            }
            else if(x > sznt){
                cout << "enter a num,that should be in your range of notes numbers.\n";
                continue;
            }
            else{
                cout << "it is your note before edit:" << notes[x-1] << "\n";
                cout << "write your edited text for note\n";
                string matn;
                cin.ignore();
                getline(cin, matn);
                notes[x - 1]= matn;
                cout << "note edited!\n";
                cout << "what do you want to do? mk or rd or ed or fd?\n";



            }

        }
        else if(dastur == fd){
            cout << "you want search a keyword in your notes? just type it!\n";
            string keyword;
            cin.ignore();
            getline(cin, keyword);
            findnotes(notes, keyword);
            cout << "what do you want to do? mk or rd or ed or fd?\n";








        }

        else{
            cout << "enter mk or rd or ex or ed!";
            continue;


        }
    }

}
