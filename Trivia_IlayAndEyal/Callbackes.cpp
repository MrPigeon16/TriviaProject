#include "Callbackes.h"

int DoesUserExist(void* data, int argc, char** argv, char** azColName)
{
    int* idPtr = static_cast<int*>(data); //this is a pointer to the fourth var of the exec request
    *idPtr = std::atoi(argv[0]);  
    return 0;
}

int DoesPasswordMatch(void* data, int argc, char** argv, char** azColName)
{
    string* namePtr = static_cast<string*>(data); //this is a pointer to the fourth var of the exec request
    *namePtr = argv[0];
    return 0;
}