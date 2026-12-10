//
// Created by arisu on 10/12/2026.
//

#ifndef KWDB_PASSWORDHASHER_H
#define KWDB_PASSWORDHASHER_H

#include <string>

class PasswordHasher {
public:
    static std::string generateHash(const std::string &pass);
    static bool verifyHash(const std::string &pass, const std::string &hash);
};

#endif //KWDB_PASSWORDHASHER_H