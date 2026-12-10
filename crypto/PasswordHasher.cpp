//
// Created by arisu on 10/12/2026.
//

#include "PasswordHasher.h"

#include <string>

/**
 *
 * first implementation using the std lib hash function.
 * Future upgrade: bcrypt
 */
std::string PasswordHasher::generateHash(const std::string &pass) {
  return std::to_string(std::hash<std::string>{}(pass));
}

bool PasswordHasher::verifyHash(const std::string &pass, const std::string &hash) {
     return generateHash(pass) == hash;
}
