//
// Created by arisu on 20/11/2026.
//

#ifndef KWDB_REQUEST_H
#define KWDB_REQUEST_H

#include "../../server/Command.h"
#include <vector>
#include <string>

struct clientConnection;

struct Request {
    Command command;
    std::vector<std::string> args;
};

#endif //KWDB_REQUEST_H