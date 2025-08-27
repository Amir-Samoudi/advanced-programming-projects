#include <iostream>
#include <vector>
#include <string>

using namespace std;

const string OPEN_BRANCH_INDENT = "|  ";
const string CLOSED_BRANCH_INDENT = "   ";
const string HEAD_BRANCH_INDENT = "|__";

struct item
{
    string name;
    vector<int> children_list;
};

void get_items(int &number_items, int &max_depth, vector<item> &items_list)
{

    item root;
    root.name = "root";
    items_list.push_back(root);
    cin >> number_items;
    cin >> max_depth;
    for (int i = 1; i <= number_items; ++i)
    {
        item new_item;
        int parent_number;
        cin >> new_item.name;
        cin >> parent_number;
        items_list[parent_number].children_list.push_back(i);
        items_list.push_back(new_item);
    }
}

void Print_Children_List(const vector<int> &children_list, const vector<item> &items_list, const int &max_depth, const int &number_items,
                         int current_depth = 1, int current_item = 0, string past_indent = "", int index = 0)
{

    if (children_list.size() == 0)
        return;
    else if (index >= children_list.size())
        return;
    else if (current_item > number_items)
        return;
    else if (current_depth > max_depth)
        return;

    cout << past_indent << HEAD_BRANCH_INDENT << items_list[children_list[index]].name << endl;
    string new_indent;
    if (index < children_list.size() - 1)
        new_indent = OPEN_BRANCH_INDENT;
    else
        new_indent = CLOSED_BRANCH_INDENT;

    Print_Children_List(items_list[children_list[index]].children_list, items_list, max_depth, number_items, current_depth + 1,
                        children_list[index], past_indent + new_indent, 0);

    Print_Children_List(children_list, items_list, max_depth, number_items, current_depth, current_item, past_indent, index + 1);
}

int main()
{

    int number_items;
    int max_depth;
    vector<item> items_list;

    get_items(number_items, max_depth, items_list);

    vector<int> root_children = items_list[0].children_list;
    Print_Children_List(root_children, items_list, max_depth, number_items);

    return 0;
}