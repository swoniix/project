#include <iostream>
#include <cwchar>

using namespace std;

class Buffer
{
private:
  wchar_t *ptr;
  int length;

public:
  Buffer(int size)
  {
    length = size;
    ptr = new wchar_t[length];
  }

  ~Buffer()
  {
    delete[] ptr;
  }

  Buffer(const Buffer &) = delete;
  Buffer &operator=(const Buffer &) = delete;

  Buffer(Buffer &&other)
  {
    ptr = other.ptr;
    length = other.length;
    other.ptr = nullptr;
    other.length = 0;
  }

  Buffer &operator=(Buffer &&other)
  {
    if (this != &other)
    {
      delete[] ptr;
      ptr = other.ptr;
      length = other.length;
      other.ptr = nullptr;
      other.length = 0;
    }
    return *this;
  }

  wchar_t *data()
  {
    return ptr;
  }

  int size() const
  {
    return length;
  }

  wchar_t *release()
  {
    wchar_t *temp = ptr;
    ptr = nullptr;
    length = 0;
    return temp;
  }
};
int main()
{
  const wchar_t *text = L"Hello world";
  int len = wcslen(text);
  Buffer buf(len + 1);
  wcscpy(buf.data(), text);
  wcout << buf.data() << endl;
}
