#include <iostream>
#include "encoded-strings.h"

int main()
{
    constexpr auto es = EncodedStrings::EncodedString{"Hello World"};
    constexpr auto not_secret = "not a secret";
    std::cout << es.decode() << std::endl;
    return 0;
}
