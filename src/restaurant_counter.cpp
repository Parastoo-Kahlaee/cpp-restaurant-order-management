#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;

class Time
{
    private:
    long long int current_time;
    long long int payment_time;
    long long int passed_time;
    public:
    Time()
    {
        current_time = 0;
        payment_time = 0;
        passed_time = 0;
    }
    void set_current(string timestamp)
    {        
        //previous_time = current_time; ////////
        int hours = (timestamp[0] - '0') * 10 + (timestamp[1] - '0');
        int mins = (timestamp[3] - '0') * 10 + (timestamp[4] - '0');
        current_time = 60 * hours + mins;
        passed_time = current_time - payment_time;
    }
    void set_payment(string timestamp)
    {
        int hours = (timestamp[0] - '0') * 10 + (timestamp[1] - '0');
        int mins = (timestamp[3] - '0') * 10 + (timestamp[4] - '0');
        payment_time = 60 * hours + mins;
    }
    friend void pending(string);
    friend bool payment(int, string);

};
//Time timer;

class Table
{
    private:
    //int number;
    int capacity;
    int full; // 0 for free , 1 for pending , 2 for full
    Time timer;
    public:
    Table(int capacity)//int number, 
    {
        //this -> number = number;
        this -> capacity = capacity;
        this -> full = 0;
    }
    friend class Order;
    friend int match_table(int);
    friend bool order(string);
    friend bool payment(int, string);
    friend void pending(string);
    friend bool table_status(int, string);
    friend bool general_status(string);
};
vector<Table> tables;

class Food
{
    private:
    string name;
    long long int price;
    int count;
    public:
    Food(string name, long long int price)
    {
        this -> name = name;
        this -> price = price; // at the end we will multiply the money by 1000.
        this -> count = 0;
    }
    friend class Order;
    friend int find_order (string);
    friend bool order(string);
    friend void set_food();
};
vector<Food> foods;

class Order
{
    private:
    long long int payment;
    int people;
    int table_num;
    bool waiting;
    bool eating;
    public:
    //int flag;
    /*void find_order(string list)
    {
        string name = "";
        for (int i = 0; i < list.size(); i++)
        {
            if (list[i] == 'X')
            {
                i++;
                for (int j = 0; j < foods.size(); j++)
                {
                    if (name == foods[j].name)
                    {
                        foods[j].count = list[i];
                    }
                }
                //i++;
                name = "";
            }
            else if(list[i] == ' ' && list[i + 2] == ' ')
            {
                people = list[i + 1] - '0';
                string timestamp = "";
                for (int j = 0; j < list.size(); j++)
                    timestamp.push_back(list[i + 3 + j]);
                timer.set_current(timestamp);
                break;
            }
            else    
                name.push_back(list[i]);

            //flag = i;
        }
        //int table_num = list[flag + 1];
        //Table table(table_num);/////////////////////// fix this.

    }*/
    /*Order(string list)
    {
        people = find_order(list);
        for (int i = 0; i < foods.size(); i++)
            payment = payment + foods[i].count * foods[i].price;
        table_num = match_table(people); // if -1 can't take order ir 0 goes to waiting list.
        // it's probably better to put it outside the class.
    }*/
    Order(long long int payment, int people, int table_num)
    {
        this -> payment = payment;
        this -> people = people;
        this -> table_num = table_num;
        if (table_num == 100)
        {
            this -> waiting = true;
            this -> eating = false;
        }
        else 
        {
            this -> waiting = false;
            this -> eating = true;
        }
    }
    /*Order(long long int payment, int people)
    {
        this -> payment = payment;
        this -> people = people;
        
    }*/
    void set_table_num(int table_num)
    {
        this -> table_num = table_num;
        this -> waiting  = false;
    }
    friend bool payment(int, string);
    friend void pending(string);
    friend bool order_status(int, string);
    friend bool general_status(string);
};
vector<Order> orders;
//vector<Order> waiting_list;

///////////////////////////////////////////////////////////////////////////////////////////////////

void set_food()
{
    for (int i = 0; i < foods.size(); i++)
        foods[i].count = 0;
}

string main_timestamp = "";
int find_order(string list)////////////////////////need to fix thiiiiiiiiis !!!!!!!!!!!!!!!!!
{
    string name = "";
    int people;
    for (int i = 0; i < list.size(); i++)
    {
        if (list[i] == 'X')
        {
            i++;
            for (int j = 0; j < foods.size(); j++)
            {
                if (name == foods[j].name)
                {
                    int num = 0, counter;
                    for ( int k = 0; list[i + k] <= '9' && list[i + k] >= '0'; k++)
                    {
                        num = num * 10 + (list[i + k] - '0');
                        counter = k;
                    }
                    foods[j].count = num;
                    i = i + counter;
                }
            }
            //i++;
            name = "";
        }
        else if(list[i] == ' ' && list[i + 1] <= '9' && list[i + 1] >= '0')
        {
            i++;
            int num = 0, counter;
                for ( int k = 0; list[i + k] <= '9' && list[i + k] >= '0'; k++)
                {
                    num = num * 10 + (list[i + k] - '0');
                    counter = k;
                }
            people = num;
            for (int j = 0; j < list.size(); j++)
                main_timestamp.push_back(list[i + counter + 2 + j]);
            //timer.set_current(timestamp);
            return people;
        }
        else if (list[i] != ' ')   
            name.push_back(list[i]);

        //flag = i;
    }
    return 0;
    //int table_num = list[flag + 1];
    //Table table(table_num);/////////////////////// fix this.

}

int match_table(int people) // should give the table with min capacity and it's not working :/
{
    int flag = 0;
    int min;
    for (int i = 0; i < tables.size(); i++)
    {
        if (people <= tables[i].capacity)
        {
            flag = 1;
            min = i;
            if (tables[i].full == 0)
            {
                flag = 2;
                break;
                //cout << "please sit at table number " << i + 1 <<endl;
                //tables[i].full = 2;
                //return i;
            }
            //break;              
        }  
    }
    for (int i = 0; i < tables.size() && flag != 0; i++)
    {
        if (tables[i].capacity < tables[min].capacity && people <= tables[i].capacity && tables[i].full == 0)
            {
                min = i;  
                flag = 2;
            } 
    }
    if (flag == 2)
    {
        tables[min].full = 2;
        return min;
    }
    if (flag == 1)
    {
        //cout << "please wait for free table." << endl;
        return 100;
    }
    //cout << "not enough seat." << endl;
    return 101;
}

void pending(string timestamp)
{
    int flag = 0;
    for (int i = 0; i < tables.size(); i++)
    {
        if (tables[i].full == 1)
        {
            tables[i].timer.set_current(timestamp);
            if (tables[i].timer.passed_time >= 2)
            {
                tables[i].full = 0;
                flag = 1;
            }
        }
    }
    if (flag == 1)
    {
        for (int j = 0; j < orders.size(); j++)
            {
                
                if (orders[j].table_num == 100)//tables[i].number
                {
                    int dummy = match_table(orders[j].people);
                    if (dummy < 100 && dummy >= 0)
                    {
                        tables[dummy].full = 2;
                        orders[j].table_num = dummy;
                        orders[j].waiting = false;
                        orders[j].eating = true;
                        break;
                    }
                // may need to erase from waiting list.
                }
            }
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////

long long int money2 = 0;
bool order(string order)
{
    set_food();
    int people = find_order(order);
    pending(main_timestamp);
    main_timestamp = "";
    int dummy = match_table(people);
    int payment = 0;
    if (dummy >= 0 && dummy < 100) //
    {
        cout << "please sit at table number " << dummy + 1 << "." << endl;
        for (int i = 0; i < foods.size(); i++)
            payment = payment + (foods[i].count) * (foods[i].price);
        money2 = money2 + payment;
        //tables[dummy].full = 2;
        orders.push_back(Order(payment, people, dummy));
        return true;
    }
    if (dummy == 100 )
    {
        cout << "please wait for free table." << endl;
        for (int i = 0; i < foods.size(); i++)
            payment = payment + (foods[i].count) * (foods[i].price);
        money2 = money2 + payment;
        orders.push_back(Order(payment, people, dummy));
        //waiting_list.push_back(Order(payment, people, dummy));
        return true;
    }
    cout << "not enough seat." << endl;
    return true;
}

long long int money1 = 0;
bool payment(int idx, string timestamp)
{
    //timer.set_current(timestamp);
    pending(timestamp);
    if (orders[idx - 1].waiting == true)
    {
        cout << "pays after eating." << endl;
        return true;
    }
    cout << "you should pay " << orders[idx - 1].payment << " Toman." << endl;
    money1 = money1 + orders[idx - 1].payment;
    tables[orders[idx - 1].table_num].full = 1;
    tables[orders[idx - 1].table_num].timer.set_payment(timestamp);
    orders[idx - 1].eating = false;
    return true;
}

bool order_status(int id, string timestamp)
{
    pending(timestamp);
    if (orders[id - 1].waiting == true)
    {
        cout << "WAITING" << endl;
        return true;
    }
    if (orders[id - 1].eating == true)
    {
        cout << "EATING" << endl;
        return true;
    }
    cout << "DONE" << endl;
    return true;

}

bool table_status(int table, string timestamp)
{
    pending(timestamp);
    if (tables[table - 1].full == 0)
    {
        cout << "FREE" << endl;
        return true;
    }
    if (tables[table - 1].full == 1)
    {
        cout << "PENDING" << endl;
        return true;
    }
    if (tables[table - 1].full == 2)
    {
        cout << "BUSY" << endl;
        return true;
    }
    return true;
}

bool general_status(string timestamp)
{    
    pending(timestamp);
    int num_waiting = 0, num_eating = 0, num_done = 0;
    int num_empty = 0, num_pending = 0, num_full = 0;
    cout << money1 << " ";
    cout << (money2 - money1) << " ";
    for (int i = 0; i < orders.size(); i++)
    {
        if (orders[i].waiting == true)
            num_waiting ++;
        else if (orders[i].eating == true)
            num_eating ++;
        else 
            num_done ++;
    }
    cout << num_waiting << " ";
    cout << num_eating << " ";
    cout << num_done << " ";
    for (int i = 0; i < tables.size(); i++)
    {
        if (tables[i].full == 0)
            num_empty ++;
        else if (tables[i].full == 1)
            num_pending ++;
        else
            num_full ++;
    }
    cout << num_empty << " ";
    cout << num_pending << " ";
    cout << num_full << endl;
    return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////////

int main()
{
    int n, m, k;
    string input, food_name;
    long long int cost; 
    cin >> n >> m >> k;
    int s[k];
    //cin.ignore();
    for (int i = 0; i < m; i++)
    {
        cin >> food_name >> cost;
        foods.push_back(Food(food_name, cost));
    }
    for (int i = 0; i < k; i++)
        cin >> s[i];

    for (int i = 0; i < k; i++)
        tables.push_back(Table(s[i]));

    for (int i = 0; i < n; i++)
    {
        cin >> input;
        if (input == "order")
        {
            string order_;
            getline(cin, order_);
            //cin.ignore();
            order(order_);
        }
        else if (input == "payment")
        {
            int idx;
            string timestamp;
            cin >> idx >> timestamp;
            payment(idx, timestamp);
        }
        else if (input == "order-status")
        {
            int id;
            string timestamp;
            cin >> id >> timestamp;
            order_status(id, timestamp);
        }
        else if (input == "table-status")
        {
            int table;
            string timestamp;
            cin >> table >> timestamp;
            table_status(table, timestamp);
        }
        else if (input == "general-status")
        {
            string timestamp;
            cin >> timestamp;
            general_status(timestamp);
        }
        input.clear();
    }
}
