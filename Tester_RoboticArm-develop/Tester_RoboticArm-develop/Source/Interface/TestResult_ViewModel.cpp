#include "TestResult_ViewModel.h"

TestResult_ViewModel::TestResult_ViewModel(Devices_Controller *controller) :
    m_controller(controller)
{
    connect(controller, &Devices_Controller::testListReady,     this, &TestResult_ViewModel::testResultHandler);
    connect(controller, &Devices_Controller::testStateUpdate,   this, &TestResult_ViewModel::testStateUpdate);
    connect(controller, &Devices_Controller::channelListUpdate, this, &TestResult_ViewModel::channelListUpdate);
    connect(controller, &Devices_Controller::groupStateReset,   this, &TestResult_ViewModel::groupStateReset);
}

TestResult_ViewModel::~TestResult_ViewModel()
{
    m_groupList.ClearAndDelete();
}

ObjectListModel *TestResult_ViewModel::Groups()
{
    return &m_groupList;
}

void TestResult_ViewModel::testStateUpdate(Test_Base::TestStateEnum testState, QString groupName, QString name)
{
    for(int _count = 0; _count < m_groupList.count(); _count++)
    {
        TestResult_Group_ViewModel* _groupVM = static_cast<TestResult_Group_ViewModel*>(m_groupList.get(_count));
        if(_groupVM->groupName() == groupName)
        {
            for(int _countAux = 0; _countAux < _groupVM->Tests()->count(); _countAux++)
            {
                TestResult_Item_ViewModel* _itemVM = static_cast<TestResult_Item_ViewModel*>(_groupVM->Tests()->get(_countAux));
                if(_itemVM->name() == name)
                {
                    _itemVM->testStateSet(testState);
                    _groupVM->verifyTestState();
                }
            }
        }
    }
}

void TestResult_ViewModel::channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription)
{
    QJsonObject _jsonRepair;
    for(int _countGroup = 0; _countGroup < m_groupList.count(); _countGroup++)
    {
        TestResult_Group_ViewModel* _groupVM = static_cast<TestResult_Group_ViewModel*>(m_groupList.get(_countGroup));
        if(_groupVM->groupName() == groupName)
        {
            repairSuggestion(groupName, _jsonRepair);
            for(int _countItem = 0; _countItem < _groupVM->Tests()->count(); _countItem++)
            {
                TestResult_Item_ViewModel* _itemVM = static_cast<TestResult_Item_ViewModel*>(_groupVM->Tests()->get(_countItem));
                if(_itemVM->name() == name)
                {
                    TestResult_ItemError_ViewModel* _itemErrorVM = new TestResult_ItemError_ViewModel();
                    QJsonObject _erro = findErrorsByName(_jsonRepair, name);
                    QJsonObject _titleDescription = displayChannelErrors(_erro, channel);

                    QJsonArray titles = _titleDescription["titles"].toArray();
                    QJsonArray descriptions = _titleDescription["descriptions"].toArray();

                    int size = qMin(titles.size(), descriptions.size()); // Garantir que iteramos pelo menor tamanho

                    for (int i = 0; i < size; ++i)
                    {
                        TestResult_RepairSuggestion_ViewModel* _repSugVM = new TestResult_RepairSuggestion_ViewModel();
                        _repSugVM->titleSet(titles[i].toString());
                        _repSugVM->descriptionSet(descriptions[i].toString());
                        _itemVM->ItemRepair()->append(_repSugVM);
                        _itemErrorVM->RepairSuggestion()->append(_repSugVM);
                    }
                    _itemErrorVM->setChannel(channel);
                    _itemErrorVM->errorDescriptionSet(errorDescription);
                    _itemVM->ItemError()->append(_itemErrorVM);
                }
            }
        }
    }
}



void TestResult_ViewModel::groupStateReset()
{
    for(int _count = 0; _count < m_groupList.count(); _count++)
    {
        TestResult_Group_ViewModel* _groupVM = static_cast<TestResult_Group_ViewModel*>(m_groupList.get(_count));
        for(int _countAux = 0; _countAux < _groupVM->Tests()->count(); _countAux++)
        {
            TestResult_Item_ViewModel* _itemVM = static_cast<TestResult_Item_ViewModel*>(_groupVM->Tests()->get(_countAux));
            _itemVM->testStateSet(Test_Base::TestStateEnum::NotTested);
            _groupVM->setTestState(Test_Base::TestStateEnum::NotTested);
            _itemVM->ItemError()->clear();
            _itemVM->changeIcon();
            _groupVM->changeIcon();

        }
        _groupVM->setTestState(Test_Base::TestStateEnum::NotTested);
        _groupVM->changeIcon();
    }
}

void TestResult_ViewModel::testResultHandler(QVector<Test_Base *> &testResult)
{
    loadFromList(testResult);
}

TestResult_Group_ViewModel *TestResult_ViewModel::findGroup(Test_Base *test)
{
    for(int _count = 0; _count < m_groupList.count(); _count++)
    {
        TestResult_Group_ViewModel* _groupVM = static_cast<TestResult_Group_ViewModel*>(m_groupList.get(_count));
        if(_groupVM->groupName() == test->groupName)
            return _groupVM;
    }
    return nullptr;
}

void TestResult_ViewModel::loadFromList(QVector<Test_Base *> &testResult)
{
    foreach(Test_Base* test, testResult)
    {
        TestResult_Group_ViewModel* _groupVM = findGroup(test);
        if(_groupVM == nullptr)
        {
            _groupVM = new TestResult_Group_ViewModel(test);
            m_groupList.append(_groupVM);
        }
        TestResult_Item_ViewModel* _itemVM = _groupVM->findItem(test);
        if(_itemVM == nullptr)
        {
            _itemVM = new TestResult_Item_ViewModel(test);
            _groupVM->Tests()->append(_itemVM);
        }
    }
}

QJsonObject TestResult_ViewModel:: loadJson(QString filename)
{
    // Crie um objeto QFile e abra o arquivo no modo de leitura
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for reading:" << filename;
        return QJsonObject();
    }

    // Leia todo o conteúdo do arquivo
    QByteArray fileData = file.readAll();
    file.close();

    // Parse o conteúdo JSON
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "Error parsing JSON:" << parseError.errorString();
        return QJsonObject();
    }
    QJsonObject _jsonObj = jsonDoc.object();

    // Retorne o objeto QJsonObject
    return _jsonObj;
}

void TestResult_ViewModel:: repairSuggestion(QString groupName, QJsonObject &jsonRepair)
{
    //QJsonObject jsonRepair;
    if(groupName == QString("Fontes Internas"))
    {
        jsonRepair = loadJson(":/Assets/fontes_internas.json");
    }
    else if(groupName == QString("Saídas de Injeção"))
    {
        jsonRepair = loadJson(":/Assets/saidas_injecao.json");
    }
    else if(groupName == QString("Saídas de Ignição"))
    {
        jsonRepair = loadJson(":/Assets/saidas_ignicao.json");
    }
    else if(groupName == QString("Saídas de Ponte H"))
    {
        jsonRepair = loadJson(":/Assets/saidas_ponteH.json");
    }
    else if(groupName == QString("Saídas Analógicas"))
    {
        jsonRepair = loadJson(":/Assets/saidas_analogicas.json");
    }
    else if(groupName == QString("Entradas Brancas"))
    {
        jsonRepair = loadJson(":/Assets/entradas_brancas.json");
    }
    else if(groupName == QString("Acelerômetro e Giroscópio") || groupName == QString("Entradas de RPM e Fase") || groupName == QString("Entradas de VR") || groupName == QString("Entradas de Gear") || groupName == QString("Sensor MAP") || groupName == QString("Sonda Lambda"))
    {
        jsonRepair = loadJson(":/Assets/sensores_entrada.json");
    }
    else if(groupName == "Interface" || groupName == QString("Entrada de Áudio") || groupName == QString("Saída de Áudio") || groupName == QString("Memórias") || groupName == "GPS" || groupName == QString("Conexão WiFi")
            || groupName == "Ethernet" || groupName == "Rede CAN" || groupName == "USB")
    {
        jsonRepair = loadJson(":/Assets/interface.json");
    }
    else
    {
        QJsonObject();
    }

}

QJsonObject TestResult_ViewModel::findErrorsByName(QJsonObject jsonObject, QString name)
{

    for (const auto &key : jsonObject.keys()) {
        QJsonObject item = jsonObject.value(key).toObject();
        QString itemName = QString(item.value("name").toString());

        if (itemName == name) {
            return item.value("erros").toObject();
        }
    }
    return QJsonObject();
}

int TestResult_ViewModel::extrairNumero(const QString& str)
{
    QRegularExpression re("\\d{1,2}$");
    QRegularExpressionMatch match = re.match(str);
    if (match.hasMatch()) {
        return match.captured(0).toInt();
    } else {
        throw std::invalid_argument("Nenhum número encontrado no final da string: " + str.toStdString());
    }
}

QJsonObject TestResult_ViewModel::displayChannelErrors(QJsonObject errorsObject, QString comparisonString)
{
    int comparisonNumber = extrairNumero(comparisonString);

    for (const auto &channelKey : errorsObject.keys()) {
        int channelNumber = extrairNumero(channelKey);

        if (channelNumber == comparisonNumber) {
            return errorsObject.value(channelKey).toObject();
        }
    }
    return QJsonObject();
}



