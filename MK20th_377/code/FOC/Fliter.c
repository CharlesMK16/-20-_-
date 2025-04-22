#include "Fliter.h"

void LowPassFliter(uint8 Alpha,float* Data,float Last_Data)
{
    if(fabs(*Data-Last_Data)>2*fabs(Last_Data)||fabs(*Data-Last_Data)>1000)Alpha=98;//ль╠П╢С╪Б╥Е

    *Data=(Alpha*Last_Data+(100-Alpha)*(*Data))/100;
}
