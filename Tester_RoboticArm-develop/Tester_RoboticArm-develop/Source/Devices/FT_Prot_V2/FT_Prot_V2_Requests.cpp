#include "FT_Prot_V2_Requests.h"

FT_Prot_V2_Requests::FT_Prot_V2_Requests() :
    isFinished(false),
    haveError(false),
    Command(),
    Response()
{

}

void FT_Prot_V2_Requests::Reset()
{
    isFinished = false;
    haveError = false;//;
    State = FT_Prot_V2_Requests::Transmiting;
    Retries = 3;
    RetryNr = 0;
    TimeStamp = 0;
    Timeout = 100;
}
