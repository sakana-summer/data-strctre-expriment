#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

typedef struct phone
{
    char name[20];
    char birthday[20];
    char telephone[20];
    char address[50];
}phone;

typedef struct phonebook
{
    phone contacts[100];
    int count;
}phonebook;

phonebook* createPhonebook() {
    phonebook* newPhonebook = new phonebook;
    newPhonebook->count = 0;
    return newPhonebook;
}

void menu() {
    cout << "1. 添加联系人" << endl;
    cout << "2. 删除联系人" << endl;
    cout << "3. 查找联系人" << endl;
    cout << "4. 显示所有联系人" << endl;
    cout << "5. 退出" << endl;
}

void outputphonebook(phonebook* pb) {
    cout << "通讯录中共有" << pb->count << "个联系人" << endl;
    for (int i = 0; i < pb->count; i++) {
        cout << "姓名：" << pb->contacts[i].name << endl;
        cout << "生日：" << pb->contacts[i].birthday << endl;
        cout << "电话：" << pb->contacts[i].telephone << endl;
        cout << "地址：" << pb->contacts[i].address << endl;
    }
}

phone* serchbyname(phonebook* pb, char* name)
{
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return &pb->contacts[i];
        }
    }
    return NULL;
}
phone* serchbytelephone(phonebook* pb, char* telephone)
{
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].telephone, telephone) == 0) {
            return &pb->contacts[i];
        }
    }
    return NULL;
}
phone* serchbybirthday(phonebook* pb, char* birthday)
{
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].birthday, birthday) == 0) {
            return &pb->contacts[i];
        }
    }
    return NULL;
}
phone* serchbyaddress(phonebook* pb, char* address)
{
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].address, address) == 0) {
            return &pb->contacts[i];
        }
    }
    return NULL;
}

bool InsertContact(phonebook* pb) {
    if (pb->count >= 100) {
        cout << "通讯录已满，无法添加联系人" << endl;
        return false;
    }

    phone newContact;
    cout << "请输入联系人姓名：";
    cin >> newContact.name;
    cout << "请输入联系人生日：";
    cin >> newContact.birthday;
    cout << "请输入联系人电话：";
    cin >> newContact.telephone;
    cout << "请输入联系人地址：";
    cin >> newContact.address;
    pb->contacts[pb->count] = newContact;
    pb->count++;
    cout << "添加成功" << endl;
    return true;
}

bool DeleteContact(phonebook* pb, char* name) {
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            cout << "删除成功" << endl;
            return true;
        }
    }
    cout << "未找到联系人" << endl;
    return false;
}

void SearchContact(phonebook* pb, char* name) {
    phone* contact = serchbyname(pb, name);
    if (contact != NULL) {
        cout << "姓名：" << contact->name << endl;
        cout << "生日：" << contact->birthday << endl;
        cout << "电话：" << contact->telephone << endl;
        cout << "地址：" << contact->address << endl;
    }
    else {
        cout << "未找到联系人" << endl;
    }
}

void ShowAllContacts(phonebook* pb) {
    outputphonebook(pb);
}

void exitProgram() {
    cout << "退出程序" << endl;
    exit(0);
}

int main()
{
    phonebook* pb = createPhonebook();
    int choice;

    while (true) {
        menu();
        cout << "请输入操作选项：";
        cin >> choice;

        switch (choice) {
        case 1: {
            InsertContact(pb);
            break;
        }
        case 2: {
            char name[20];
            cout << "请输入要删除的联系人姓名：";
            cin >> name;
            DeleteContact(pb, name);
            break;
        }
        case 3: {
            char searchName[20];
            cout << "请输入要查找的联系人姓名：";
            cin >> searchName;
            SearchContact(pb, searchName);
            break;
        }
        case 4: {
            ShowAllContacts(pb);
            break;
        }
        case 5: {
            exitProgram();
            break;
        }
        default: {
            cout << "无效的操作选项，请重新输入" << endl;
            break;
        }
        }
    }
    return 0;
}