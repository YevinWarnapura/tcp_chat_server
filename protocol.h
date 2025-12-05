#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <string>

class Protocol {
public:
    static std::string encode(const std::string &msg);
    static std::string decode(const std::string &raw);
};

#endif