#include "Callbackes.h"

int DoesUserExist(void* data, int argc, char** argv, char** azColName)
{
    int* idPtr = static_cast<int*>(data); //this is a pointer to the fourth var of the exec request
    *idPtr = std::atoi(argv[0]);  
    return 0;
}

