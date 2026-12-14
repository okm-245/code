#include <iostream>
#include <cstring>
using namespace std;

/*
	定义文件类File
*/

class File
{
public:
    File(const char *_filename)
    {
        filename = new char[20];
        strcpy(filename, _filename);

        fileStream.open(filename);
        if (!fileStream.is_open())
        {
            cout<<"失败"<<endl;
			return 0;
        }
    }
    ~File()
    {
        if (fileStream.is_open())
        {
            fileStream.close();
        }
        delete[] filename;
    }

private:
    char *filename;
    std::ifstream fileStream; // 这里以读文件为例，如果需要读写可以使用fstream
};
int main()
{
	
	return 0; 
}
