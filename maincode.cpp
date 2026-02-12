#include<bits/stdc++.h>
using namespace std;

//tokenize function changes "Machine Learning, DSA, AI are fun" to {"machine", "learning", "dsa", "ai", "are", "fun"}
vector<string>tokenize(const string &txt){
    vector<string>words;
    string ourWord;
    for(char c: txt){
        if(isalpha(c)){
            ourWord.push_back(tolower(c));
        }
        else{
            if(!ourWord.empty()){
                words.push_back(ourWord);
                ourWord.clear();
            }
        }
    }
    if(!ourWord.empty()){
        words.push_back(ourWord);
        ourWord.clear();
    }

    return words;

}

//loadDocument function will check if the entered file opens successfully or not, if yes, we'll count frequency of each word appeared in each file 
void loadDocument(map<string, map<string, int>>&termFrequency, const vector<string>&files, vector<string>&documents){
    for(const string &s:files){
        ifstream input(s);
        //this connects the file s (say doc1.txt) to a variable named input
        
        if(!input.is_open()){
            cout<<"Failed to open " <<s <<endl;
        }
        //checks if there exists a file named input or not
        else{
            documents.push_back(s);
            //out of all files in vector<string>files, the vector<string>document will contain those file which succesfully open
            string line;
            while(getline(input, line)){
                vector<string>words=tokenize(line);
                for(const string &word: words){
                    termFrequency[word][s]++;
                }
            }
            input.close();

        }
    }
}

//IDF = inverse document frequency = log(total no. of documents/no. of documents searched word appreared in) which tells us how rare/common is the word across all documents
void computeIDF(const vector<string>&documents, const map<string, map<string, int>>&termFrequency, map<string, double>&idf ){
    for(const auto &value : termFrequency ){
        string word=value.first;
        int documentsWordIsIn =value.second.size();
        //here value.second gives us all the maps for value.first so value.second.size() tells us how many total mappings like this for each word exist

        idf[word]=log((double)documents.size()/documentsWordIsIn); 
    }
}

//tf and idf both are calculated for a word whereas tf*idf is calculated for a document
// tf*idf of a document will be higher if word appears many times across one of the documents or if the word is very rare across all the documents 
vector<pair<string, double>>search(const map<string, map<string, int>>&termFrequency, const map<string, double>&idf, const string &query){
    map<string, double>score;
    vector<string>queryWords=tokenize(query);
    for(auto &searchedWord: queryWords){
        if(termFrequency.find(searchedWord)==termFrequency.end()){
            continue;
        }
        else{
            for(auto allDOCSforaWord: termFrequency.at(searchedWord)){
                const string &document=allDOCSforaWord.first;
                int tf=allDOCSforaWord.second;
                score[document]=score[document]+tf*idf.at(searchedWord);
            }
        }
    }
    vector<pair<string, double>>results(score.begin(), score.end());
    sort(results.begin(), results.end(), [](auto &a, auto &b){
         return a.second>b.second;
    });

    return results;
}


int main(){
    vector<string>files={"doc1.txt", "doc2.txt", "doc3.txt"};
    map<string, map<string, int>>termFrequency;
    vector<string>documents;
    map<string, double>idf;

    loadDocument(termFrequency, files, documents);
    computeIDF(documents, termFrequency, idf);
    string Query;
    cout<<"Enter search Query: ";
    getline(cin, Query);
    vector<pair<string, double>>results=search(termFrequency, idf, Query);
    if(results.empty()){
        cout<<"No Search Results found"<<endl;
    }
    else{
        cout<<"The search results are: "<<endl;
        for(auto result: results){
            cout<<result.first<<" (with a score of: "<<result.second<<")"<<endl;
        }
    }
    return 0;
}


