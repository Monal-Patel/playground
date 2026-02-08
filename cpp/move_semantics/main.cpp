#include <iostream>
#include <cstring>

class String
{
  public:
    String()=default;
    String(const char* str)
    {
      printf("Created\n");
      m_size = strlen(str);
      m_data = new char[m_size];
      memcpy(m_data,str,m_size);
    }

    ~String()
    {
      printf("Destroyed\n");
      delete m_data;
    }

    String(const String& other)
    {
      printf("Copied\n");
      m_size = other.m_size;
      m_data = new char[m_size];
      memcpy(m_data,other.m_data,m_size);
    }

    // move constructor
    String(String&& rhs) {
      printf("Moved\n");
      m_size = rhs.m_size;
      m_data = rhs.m_data;

      rhs.m_size = 0;
      rhs.m_data = nullptr;
    }

    void Print() {

      for (uint32_t i=0; i<m_size;i++)
      {
        printf("%c",m_data[i]);
      }
      printf("\n");
    }
    

  private:
    char* m_data;
    uint32_t m_size;
};


class Entity{
  public:
  Entity(const String& name) 
            : m_Name(name)
  {
  }

  Entity(String&& name) 
            : m_Name(std::move(name))
  {
  }

  void PrintName()
  {
    m_Name.Print();
  }

  private:
  String m_Name;
};


int main()
{

  Entity entity(String("Monal"));

  entity.PrintName();

return 0;
}