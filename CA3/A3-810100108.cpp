#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int PASSED_TWO_ARG = 3;
const char COMMA_DELIMETER = ',';
const char SEMICOLON_DELIMETER = ';';
const char COLON_DELIMETER = ':';
const string EQUALLY = "equally";
const string UNEQUALLY = "unequally";
const string ADJUSTMENT = "adjustment";

struct files_path
{
    string users;
    string spending;
};

struct user
{
    string name;
    double account_balance;
};

struct payer_borrower
{
    string name;
    double amount;
};

struct spending
{
    string type;
    vector<payer_borrower> payers;
    vector<payer_borrower> borrowers;
};

struct transaction
{
    string debtor_name;
    string creditor_name;
    double amount;
};

files_path get_input_files_path(int arg_count, char *arg_vector[])
{
    files_path paths;
    if (arg_count == PASSED_TWO_ARG)
    {
        paths.users = arg_vector[1];
        paths.spending = arg_vector[2];
    }
    return paths;
}

vector<user> read_users_file(const string &file_path)
{
    vector<user> users;
    ifstream file(file_path);

    if (!file.is_open())
    {
        cerr << "Couldn't open the file - '" << file_path << "'" << endl;
        return users;
    }
    string line;
    getline(file, line);

    while (getline(file, line))
    {
        user new_user;
        new_user.name = line;
        new_user.account_balance = 0;
        users.push_back(new_user);
    }
    file.close();
    return users;
}

void split_by_colon(string input_string, string &arg1, string &arg2)
{
    stringstream ss(input_string);
    getline(ss, arg1, COLON_DELIMETER);
    if (!getline(ss, arg2))
    {
        arg2 = "0";
    }
}

vector<payer_borrower> split_by_semicolon(const string &input_string)
{

    vector<payer_borrower> users_list;
    stringstream ss(input_string);
    string token;
    while (getline(ss, token, SEMICOLON_DELIMETER))
    {
        string name, amount;
        payer_borrower new_user;
        split_by_colon(token, name, amount);
        new_user.name = name;
        new_user.amount = stof(amount);
        users_list.push_back(new_user);
    }
    return users_list;
}

vector<spending> read_spending_file(const string &file_path)
{
    vector<spending> spending_list;
    ifstream file(file_path);

    if (!file.is_open())
    {
        cerr << "Couldn't open the file - '" << file_path << "'" << endl;
        return spending_list;
    }
    string line;
    getline(file, line);

    while (std::getline(file, line))
    {
        spending new_spending;
        stringstream ss(line);
        string type, payers, borrowers;

        getline(ss, type, COMMA_DELIMETER);
        getline(ss, payers, COMMA_DELIMETER);
        getline(ss, borrowers);
        new_spending.type = type;
        new_spending.payers = split_by_semicolon(payers);
        new_spending.borrowers = split_by_semicolon(borrowers);
        spending_list.push_back(new_spending);
    }
    file.close();
    return spending_list;
}

int find_matched_user_index(const vector<user> &user_list, const string &target_name)
{
    int index = -1;
    for (const auto user : user_list)
    {
        index++;
        if (user.name == target_name)
        {
            break;
        }
    }
    return index;
}

void apply_expenses(vector<user> &user_list, const spending &spending, double &total_expense)
{
    for (const auto &payer : spending.payers)
    {
        int user_index = find_matched_user_index(user_list, payer.name);
        user_list[user_index].account_balance += payer.amount;
        total_expense += payer.amount;
    }
}

double round_down(double num, int fraction_digits)
{
    double scale = pow(10.0, fraction_digits);
    return floor(num * scale) / scale;
}

void equally_spending_handler(vector<user> &user_list, const spending &spending, const double &total_expense)
{
    double remained_expense = total_expense;
    int number_of_borrowers = spending.borrowers.size();
    if (number_of_borrowers == 0)
    {
        for (int i = 0; i < user_list.size(); ++i)
        {
            if (i == user_list.size() - 1)
            {
                user_list[i].account_balance -= remained_expense;
                continue;
            }
            user_list[i].account_balance -= round_down(total_expense / user_list.size(), 2);
            remained_expense -= round_down(total_expense / user_list.size(), 2);
        }
    }
    else
    {
        for (int i = 0; i < number_of_borrowers; ++i)
        {
            int user_index = find_matched_user_index(user_list, spending.borrowers[i].name);
            if (i == number_of_borrowers - 1)
            {
                user_list[user_index].account_balance -= remained_expense;
                continue;
            }
            user_list[user_index].account_balance -= round_down(total_expense / number_of_borrowers, 2);
            remained_expense -= round_down(total_expense / number_of_borrowers, 2);
        }
    }
}

void unequally_spending_handler(vector<user> &user_list, const spending &spending)
{
    for (int i = 0; i < spending.borrowers.size(); ++i)
    {
        int user_index = find_matched_user_index(user_list, spending.borrowers[i].name);
        user_list[user_index].account_balance -= spending.borrowers[i].amount;
    }
}

double calculate_total_adjustment_expense(const vector<payer_borrower> borrowers)
{
    double total_expense = 0;
    for (const auto &borrower : borrowers)
    {
        total_expense += borrower.amount;
    }
    return total_expense;
}

void adjustment_spending_handler(vector<user> &user_list, const spending &spending, double &total_expense)
{
    unequally_spending_handler(user_list, spending);
    total_expense -= calculate_total_adjustment_expense(spending.borrowers);
    double remained_expense = total_expense;
    int last_borrower_index = find_matched_user_index(user_list, spending.borrowers.back().name);
    for (int i = 0; i < user_list.size(); ++i)
    {
        if (i == last_borrower_index)
        {
            continue;
        }
        user_list[i].account_balance -= round_down(total_expense / user_list.size(), 2);
        remained_expense -= round_down(total_expense / user_list.size(), 2);
    }
    user_list[last_borrower_index].account_balance -= remained_expense;
}

void calculate_users_account_balance(vector<user> &user_list, const vector<spending> &spending_list)
{
    for (const auto &spending : spending_list)
    {
        double total_expense = 0;
        apply_expenses(user_list, spending, total_expense);
        if (spending.type == EQUALLY)
        {
            equally_spending_handler(user_list, spending, total_expense);
        }
        else if (spending.type == UNEQUALLY)
        {
            unequally_spending_handler(user_list, spending);
        }
        else if (spending.type == ADJUSTMENT)
        {
            adjustment_spending_handler(user_list, spending, total_expense);
        }
    }
}

void specify_debtors_and_creditors(const vector<user> &user_list, vector<user> &debtor_list,
                                   vector<user> &creditor_list)
{
    for (const auto &user : user_list)
    {
        if (user.account_balance > 0)
        {
            creditor_list.push_back(user);
        }
        else if (user.account_balance < 0)
        {
            debtor_list.push_back(user);
        }
    }
}

bool compare_debtors_or_creditors(const user &a, const user &b)
{
    if (a.account_balance != b.account_balance)
    {
        return abs(a.account_balance) > abs(b.account_balance);
    }
    else
    {
        return a.name < b.name;
    }
}

void sort_debtors_creditors(vector<user> &list)
{
    sort(list.begin(), list.end(), compare_debtors_or_creditors);
}

bool are_doubles_equal(double a, double b, double epsilon = 1e-2)
{
    return fabs(a - b) < epsilon;
}

void evaluate_simplified_transactions(vector<user> &debtor_list, vector<user> &creditor_list,
                                      vector<transaction> &transaction_list)
{
    if (debtor_list.size() == 0 || creditor_list.size() == 0)
    {
        return;
    }
    transaction new_transaction;
    new_transaction.debtor_name = debtor_list[0].name;
    new_transaction.creditor_name = creditor_list[0].name;
    if (are_doubles_equal(abs(debtor_list[0].account_balance), creditor_list[0].account_balance))
    {
        new_transaction.amount = creditor_list[0].account_balance;
        debtor_list.erase(debtor_list.begin());
        creditor_list.erase(creditor_list.begin());
    }
    else if (abs(debtor_list[0].account_balance) > creditor_list[0].account_balance)
    {
        new_transaction.amount = creditor_list[0].account_balance;
        debtor_list[0].account_balance += new_transaction.amount;
        creditor_list.erase(creditor_list.begin());
    }
    else
    {
        new_transaction.amount = abs(debtor_list[0].account_balance);
        creditor_list[0].account_balance -= new_transaction.amount;
        debtor_list.erase(debtor_list.begin());
    }

    transaction_list.push_back(new_transaction);
    evaluate_simplified_transactions(debtor_list, creditor_list, transaction_list);
}

bool compare_transactions(const transaction &a, const transaction &b)
{
    if (a.amount != b.amount)
    {
        return abs(a.amount) > abs(b.amount);
    }
    else
    {
        if (a.debtor_name != b.debtor_name)
        {
            return a.debtor_name < b.debtor_name;
        }
        else
        {
            return a.creditor_name < b.creditor_name;
        }
    }
}
void sort_transactions(vector<transaction> &transaction_list)
{
    sort(transaction_list.begin(), transaction_list.end(), compare_transactions);
}

void print_transactions(vector<transaction> &transaction_list)
{
    for (const auto &transaction : transaction_list)
    {
        cout << transaction.debtor_name << " -> " << transaction.creditor_name << ": " << transaction.amount << endl;
    }
}

int main(int argc, char *argv[])
{

    files_path input_files_path;
    input_files_path = get_input_files_path(argc, argv);

    vector<user> user_list;
    vector<spending> spending_list;
    user_list = read_users_file(input_files_path.users);
    spending_list = read_spending_file(input_files_path.spending);

    calculate_users_account_balance(user_list, spending_list);

    vector<user> debtor_list;
    vector<user> creditor_list;
    specify_debtors_and_creditors(user_list, debtor_list, creditor_list);
    sort_debtors_creditors(debtor_list);
    sort_debtors_creditors(creditor_list);

    vector<transaction> transaction_list;
    evaluate_simplified_transactions(debtor_list, creditor_list, transaction_list);
    sort_transactions(transaction_list);
    print_transactions(transaction_list);
}