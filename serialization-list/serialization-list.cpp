
#include <fstream>
#include <iostream>
#include <string>
#include <list>


struct ListNode { // ListNode модифицировать нельзя
    ListNode* prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элемент данного списка, либо `nullptr`
    std::string data; // произвольные пользовательские данные
};

class MyList {

    ListNode* head = nullptr;

    ListNode* getNode(int rand) {
        if (rand == -1) {
            return nullptr;
        }
        int i = 0;
        ListNode* cur = this->head;
        while (i != rand) {
            cur = cur->next;
            i++;
        }
        return cur;
    }

    int getNumberNode(ListNode* randNode) {
        if (randNode == nullptr) {
            return -1;
        }

        ListNode* cur = head;
        int number = 0;
        while (cur != randNode) {
            cur = cur->next;
            number++;
        }
        return number;
    }

    void addRandNodes(std::list<int> randList) {
        ListNode* cur = head;
        for (int tRand : randList) {

            cur->rand = getNode(tRand);
            cur = cur->next;
        }
    }
    
    public:

        void print() {
            ListNode* cur = head;
            while (cur) {
                std::cout << cur->data << " " << getNumberNode(cur->rand) << " ";
                cur = cur->next;
            }
        }

        void addNode(std::string tData) {
            if (head == nullptr) {
                head = new ListNode();
                head->data = tData;
            }
            else {
                ListNode* tPrev = nullptr;
                ListNode* cur = head;
                while (cur != nullptr) {
                    tPrev = cur;
                    cur = cur->next;
                }
                cur = new ListNode();
                tPrev->next = cur;
                cur->data = tData;
                cur->next = nullptr;
                cur->prev = tPrev;
            }
        }

        void serialize(std::string fileName) {
            std::ofstream out(fileName, std::ios::out | std::ios::binary);

            if (out.is_open()) {
                ListNode* cur = head;
                while (cur) {
                    std::string data = cur->data;
                    int numberNode = getNumberNode(cur->rand);
                    out.write((char*)&data, sizeof(data));
                    out.write((char*)&numberNode, sizeof(numberNode));
                    cur = cur->next;
                }
            }

            out.close();
        }

        ListNode* deserialize(std::string fileName) {

        std::string data;
        std::string random;

        std::list<int> randList;

        std::ifstream in(fileName);
        if (in.is_open())
        {
            while (std::getline(in, data, ';'))
            {
                std::getline(in, random);
                random.substr(0, random.length() - 1);
                addNode(data);
                randList.push_back(std::stoi(random));
            }
        }
        in.close();
        addRandNodes(randList);

        return head;
    }
};

int main()
{
    MyList list;
    list.deserialize("inlet.in");
    list.print();
    list.serialize("outlet.out");
    std::cout << "OK";
}
