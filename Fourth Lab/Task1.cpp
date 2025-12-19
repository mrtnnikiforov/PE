#include <iostream>
#include <string>
using namespace std;

class Item {
protected:
    string title;
    double price;
    int itemNumber;
    string mediaFormat;
    string purchaseDate;

public:
    Item(const string& t, double p, int num, const string& format, const string& date)
        : title(t), price(p), itemNumber(num), mediaFormat(format), purchaseDate(date) {}

    virtual ~Item() {}

    string getTitle() const { return title; }
    double getPrice() const { return price; }
    int getItemNumber() const { return itemNumber; }
    string getMediaFormat() const { return mediaFormat; }
    string getPurchaseDate() const { return purchaseDate; }

    void setTitle(const string& t) { title = t; }
    void setPrice(double p) { price = p; }
    void setMediaFormat(const string& format) { mediaFormat = format; }
    void setPurchaseDate(const string& date) { purchaseDate = date; }

    virtual void displayInfo() const {
        cout << mediaFormat << " with title \"" << title
             << "\" was purchased at price " << price
             << " on date " << purchaseDate << "." << endl;
    }
};

class Movie : public Item {
private:
    double rating;

public:
    Movie(const string& t, double p, int num, const string& format,
          const string& date, double r)
        : Item(t, p, num, format, date), rating(r) {}

    double getRating() const { return rating; }
    void setRating(double r) { rating = r; }

    void displayInfo() const override {
        cout << mediaFormat << " with title \"" << title
             << "\" was purchased at price " << price
             << " on date " << purchaseDate << "." << endl;
        cout << "Movie rating: " << rating << "/10" << endl;
    }
};

class Game : public Item {
private:
    string difficultyLevel;

public:
    Game(const string& t, double p, int num, const string& format,
         const string& date, const string& difficulty)
        : Item(t, p, num, format, date), difficultyLevel(difficulty) {}

    string getDifficultyLevel() const { return difficultyLevel; }
    void setDifficultyLevel(const string& difficulty) { difficultyLevel = difficulty; }

    void displayInfo() const override {
        cout << mediaFormat << " with title \"" << title
             << "\" was purchased at price " << price
             << " on date " << purchaseDate << "." << endl;
        cout << "Game difficulty level: " << difficultyLevel << endl;
    }
};

class Music : public Item {
private:
    string artists;

public:
    Music(const string& t, double p, int num, const string& format,
          const string& date, const string& art)
        : Item(t, p, num, format, date), artists(art) {}

    string getArtists() const { return artists; }
    void setArtists(const string& art) { artists = art; }

    void displayInfo() const override {
        cout << mediaFormat << " with title \"" << title
             << "\" was purchased at price " << price
             << " on date " << purchaseDate << "." << endl;
        cout << "Artists: " << artists << endl;
    }
};

int main() {
    cout << "=== Personal Media Library ===" << endl << endl;

    Movie movie1("The Shawshank Redemption", 15.99, 1001, "DVD", "2023-05-15", 9.3);
    Movie movie2("Inception", 19.99, 1002, "Blu-ray", "2023-06-20", 8.8);

    Game game1("The Witcher 3", 29.99, 2001, "DVD", "2023-07-10", "Hard");
    Game game2("Stardew Valley", 14.99, 2002, "Digital", "2023-08-05", "Easy");

    Music music1("Abbey Road", 12.99, 3001, "CD", "2023-09-01", "The Beatles");
    Music music2("Thriller", 11.99, 3002, "Vinyl", "2023-09-15", "Michael Jackson");

    cout << "--- Movies ---" << endl;
    movie1.displayInfo();
    cout << endl;
    movie2.displayInfo();
    cout << endl;

    cout << "--- Games ---" << endl;
    game1.displayInfo();
    cout << endl;
    game2.displayInfo();
    cout << endl;

    cout << "--- Music ---" << endl;
    music1.displayInfo();
    cout << endl;
    music2.displayInfo();
    cout << endl;

    cout << "--- Testing getters ---" << endl;
    cout << "Movie 1 title: " << movie1.getTitle() << endl;
    cout << "Movie 1 item number: " << movie1.getItemNumber() << endl;
    cout << "Game 1 difficulty: " << game1.getDifficultyLevel() << endl;
    cout << "Music 1 artists: " << music1.getArtists() << endl;
    cout << endl;

    cout << "--- Testing setters ---" << endl;
    movie1.setRating(9.5);
    cout << "Updated movie rating:" << endl;
    movie1.displayInfo();
    cout << endl;

    game2.setDifficultyLevel("Medium");
    cout << "Updated game difficulty:" << endl;
    game2.displayInfo();
    cout << endl;

    cout << "--- Polymorphism demonstration ---" << endl;
    Item* mediaCollection[] = {&movie1, &game1, &music1};

    for (int i = 0; i < 3; i++) {
        cout << "Item " << (i + 1) << ":" << endl;
        mediaCollection[i]->displayInfo();
        cout << endl;
    }

    return 0;
}

