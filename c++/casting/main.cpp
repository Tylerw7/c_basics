#include <iostream>
#include <string>

// int main() 
// {
//     double number = 3.89;
//     int a = int(number);

//     std::string message = "The number is: ";

//     std::cout << message << a;

//     return 0;
// }

int main()
{
    std::string* age = new std::string{"Tyler Wettach"};
    

    std::cout << age << std::endl;

    delete(age);
    age = nullptr;

    std::cout << age << std::endl;


    return 0;
}