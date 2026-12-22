#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>

class Level;

class Parser {

public:
   Level* parser(const std::string& nomFichier) const;
};



#endif // PARSER_HPP
