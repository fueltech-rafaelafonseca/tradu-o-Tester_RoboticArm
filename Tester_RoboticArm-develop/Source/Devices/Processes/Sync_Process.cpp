#include "Sync_Process.h"
//#include "Translator/Translator.h"

//Sync_Process::Sync_Process(FT_Prot_V2_Comm::FT_Prot_V2_DevData* data, Adjust* adjust, FT_Prot_V2_Comm* protocol) :
//    Process_Base(tr("Sincronizando ajustes")),
//    m_state(Sync_Process::Init),
//    m_protocol(protocol),
//    m_adjust(adjust),
//    m_actualID(0),
//    m_data(*data)

Sync_Process::Sync_Process(FT_Prot_V2_Comm::FT_Prot_V2_DevData* data, FT_Prot_V2_Comm* protocol) :
  Process_Base(tr("Sincronizando ajustes")),
  m_state(Sync_Process::Init),
  m_protocol(protocol),
  m_actualID(0),
  m_data(*data)

{
    Reset_Local();
}

void Sync_Process::Reset()
{
    Reset_Local();
}

//int Sync_Process::Progress()
//{
//    return (m_actualID * 100) / Translator::Translators_List.size();
//}

void Sync_Process::Reset_Local()
{
    m_finished = false;
    m_state = Sync_Process::Init;
}

bool Sync_Process::Exec()
{
    switch (m_state)
    {
        case Sync_Process::Init:
        {
            m_actualID = 0;
            m_state = Sync_Process::Transmit;
        }
        break;

        case Sync_Process::Transmit:
        {
//            if (m_actualID < (int)Translator::Translators_List.size())
//            {
//                if (m_protocol->FunctionData_Request(&m_data, m_actualID, *m_adjust, &m_request))
//                {
//                    m_state = Sync_Process::Finish;
//                }
//            }
//            else
//            {
//                m_state = Sync_Process::Init;
//                m_finished = true;
//                emit OnFinished();
//            }

        }
        break;

        case Sync_Process::Finish:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_actualID++;
                    emit OnProgressChanged();
                }
                m_state = Sync_Process::Transmit;
            }
        }
        break;
    }
    return m_finished;
}
