#ifndef SUDOKUGAME_USERMANAGER_H
#define SUDOKUGAME_USERMANAGER_H

#include <string>
#include <fstream>  // for ifstream, ofstream
#include "GameStructures.h"

class UserManager {
private:
    string filename;

public:
    UserManager() : filename("users.dat") {}

    bool userExists(const string& username) {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string storedUser;
        unsigned long storedHash;

        while (file >> storedUser >> storedHash) {
            if (storedUser == username) {
                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }

    bool registerUser(const string& username, const string& password) {
        if (userExists(username)) {
            return false;
        }

        ofstream file(filename, ios::app);
        if (!file.is_open()) return false;
        unsigned long hash = hashPassword(password);
        file << username << " " << hash << endl;
        file.close();
        return true;
    }

    bool validateLogin(const string& username, const string& password) {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string storedUser;
        unsigned long storedHash;

        while (file >> storedUser >> storedHash) {
            if (storedUser == username) {
                file.close();
                return (hashPassword(password) == storedHash);
            }
        }

        file.close();
        return false;
    }
};

#endif //SUDOKUGAME_USERMANAGER_H