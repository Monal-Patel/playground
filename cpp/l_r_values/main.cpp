
#include <iostream>

class temp {

};


// Rules
// cannot have L value reference equal R value reference
// unless lvalue const!


int& GetLvalue()
{
  static int value=10;
  std::cout << "value " << value << std::endl;
  return value;
}

void SetValue(int& value)
{

}


void PrintName(const std::string& name)
{
  std::cout << "[lvalue]" << std::endl;
}

void PrintName(std::string&& name)
{
  std::cout << "[rvalue]" << std::endl;
}

int main() {

  int i=10;
  // i is L value and 10 is R value

  GetLvalue() = 5;
  // SetValue(10); error: cannot bind Lvalue ref int to rvalue int

  const int& value=10; // lvalue const ref = rvalue ref
  // we have rvalue ref as the literal is simply a reference during compilation

  int& lvalue_ref=i;
  // i is l value, which is interpreted by the compiler as a reference. So we have lvalue_ref = lvalue_ref

  // int& lvalue2_ref=10; // error as we have lvalue ref = rvalue


  std::string firstName = "Monal";
  std::string lastName = "Patel";

  std::string fullName = firstName + lastName;


  PrintName(fullName); //lvalue
  PrintName(firstName + lastName); // rvalue

  // rvalues are temporary!
return 0;
}