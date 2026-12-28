#include <bits/stdc++.h>
#include <fstream>
using namespace std;


class DocumentElement{
    public:
    virtual string getContent() = 0;
    virtual ~DocumentElement() = default;
};

class Text : public DocumentElement{
    public:
    string content;
    Text(string content) : content(content){ cout << "new text element" << endl;}
    string getContent() override{
        return "Text content: " + content;
    }
};
class Image: public DocumentElement{
    public:
    string path;
    Image(string path) : path(path) { cout << "new image element" << endl;}
    string getContent() override{
        return "Image path : " + path;
    }
};

//ownership of all the documentElements belongs to the document
// so use unique_ptr for all the elements of the doc
// as soon as doc dies, all the element dies with it (composition)
// make_unique<DocumentElement> p; // make a object and hold (own) it briefly
//  unique_ptr<DocumentElement> element = move(p); // move ownership to the element

class Document{
    public:
    string user;
    string title;
    vector<unique_ptr<DocumentElement>> content;
    Document(string user,string title) : user(user),title(title){ cout << "Initialized new doc" << endl;}
    void addContent(unique_ptr<DocumentElement> element){
        content.push_back(move(element));
        cout << "new element added " << endl;
    }
};

class DocumentStorage{
    public:
    virtual void save(Document *doc) = 0;
    virtual ~DocumentStorage() = default;
};

class FileStorage : public DocumentStorage{
    public:
    int version = 1;
    void save(Document *doc) override{
        string filename = "document" + to_string(version) + ".txt";
        ofstream file(filename);
        for(auto &c : doc->content) file << c->getContent() << endl;
        file.close();
        cout << "Document Successfully saved" << endl;
        version++;
    }
};

class DocumentView{
    public:
    void getView(Document *doc){
        for(auto &c : doc->content) cout << c->getContent() << endl;
    }
};


int main(){
    string user = "user1";
    string txt = "Hello my name is Rahul";
    string path = "/home/pic1.png";
    Document *doc = new Document(user,"MyDoc"); // created New document
    doc->addContent(make_unique<Text>(txt)); // added txt
    doc->addContent(make_unique<Image>(path)); // added image
    FileStorage fd;
    fd.save(doc); // saved the document
    doc->addContent(make_unique<Text>("This is for v2"));
    fd.save(doc);
    DocumentView v;
    v.getView(doc); // view the document
    delete doc;
    return 0;
}