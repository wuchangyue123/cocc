#include <bits/stdc++.h>
#include <chrono>
using namespace std;
using namespace chrono;
const vector<string> table_locations = {
    "大厅-窗边", "大厅-中央", "大厅-靠墙", "大厅-圆台", "大厅-角落",
    "包厢a", "包厢b", "包厢c", "户外-露台", "户外-花园"
};
const vector<string> menu_items={
"凯撒沙拉,45.00,前菜",        
    "蒜蓉面包,28.00,前菜",    
    "蔬菜汤,35.00,前菜",      
    "牛排,168.00,主菜",      
    "烤鸡,98.00,主菜",        
    "意面,78.00,主菜",        
    "披萨,68.00,主菜",       
    "可乐,15.00,饮料",        
    "橙汁,25.00,饮料",        
    "咖啡,28.00,饮料",        
    "茶,20.00,饮料",          
    "提拉米苏,48.00,甜点",   
    "冰淇淋,35.00,甜点"      
};
enum class table_status{
free,reserved,occupied
};
class menuitem{
public:
string name;
string category;
double price;
menuitem(const string&n,const string&c, double p)
    :name(n),category(c),price(p){};
void show() const {
        cout << setw(20) << left << name      
             << setw(10) << left << category  
             << "?" << fixed << setprecision(2) << price << endl;
}
};
class orderitem{
public:
menuitem item;
int quantity;
string special_request;
orderitem(const menuitem&i, int q,const string & req = "")
:item(i),quantity(q),special_request(req){}
double get_total()const{
    return item.price*quantity;
}
void show() const {
cout << "  " << setw(20) << left << item.name 
             
<< setw(3) << right << quantity << "份"  
             
<< setw(10) << right << "?" << fixed << setprecision(2) << get_total();
if(!special_request.empty()){
  cout<<"(要求" <<special_request<<")";
}
cout<<endl;
}
};
class table{
private:
int id;
int capacity;
string location;
table_status status;
string customer_name;
string customer_phone;
int reserved_people;
system_clock::time_point reservation_time;
vector<orderitem> current_order; // 当前订单项
    system_clock::time_point occupied_time; // 开始占用时间
public:
table(int i,int c,const string&loc ):
id(i),capacity(c),location(loc),status(table_status::free){}
int get_id()const{return id;}
int get_capacity()const{return capacity;}
string get_location()const{return location;}
table_status get_status()const{return status;}
string 
get_status_string() const {
        switch(status) {
            case table_status::free: return "空闲";
            case table_status::reserved: return "已预订";
            case table_status::occupied: return "占用";
            default: return "未知";
        }
    }
int get_occupied_minutes()const{
if (status != table_status::occupied) return 0;
        auto now = system_clock::now();  // 当前时间
        auto duration = duration_cast<minutes>(now - occupied_time);
        // 计算时间差，转换为分钟
        return duration.count();  // 返回分钟数
}
double get_current_bill() const {
        double total = 0;
        for (const auto& item : current_order) {
            total += item.get_total();  // 累加所有订单项
        }
        return total;
    }
bool can_reserve(int people) const {
        return status == table_status::free && people <= capacity;
}
// 预订餐桌
    bool reserve(const string& name, const string& phone, 
      int people, const system_clock::time_point& time) {
        if (!can_reserve(people)) return false;  // 检查条件
customer_name = name;
        customer_phone = phone;
        reserved_people = people;
        reservation_time = time;
status=table_status::reserved;
return true;}
string get_reservation_info() const {
        if (status != table_status::reserved) return "无预订";
time_t t = system_clock::to_time_t(reservation_time);
        tm* tm = localtime(&t);
        char buffer[20];
        strftime(buffer, sizeof(buffer), "%y-%m-%d %h:%m", tm);
return customer_name + " (" + buffer + ")";
}
bool occupy(){
if(status ==table_status::free||status==table_status::reserved){
status=table_status::occupied;
occupied_time = system_clock::now();
current_order.clear();
return true;
}
return false;
}
void add_order_item(const menuitem& item, int quantity, const string& request = "") {
        if (status == table_status::occupied) {  // 只有占用状态能点餐
            current_order.emplace_back(item, quantity, request);
            // emplace_back：直接在vector末尾构造对象
        }}
vector<orderitem> get_order_items() const {
        return current_order;  // 返回当前订单
    }
double checkout(){
if(status!=table_status::occupied){
return 0;
}

double total=get_current_bill();
status=table_status::free;
customer_name.clear();
        customer_phone.clear();
        reserved_people = 0;
        current_order.clear();

return total;
}
void clear_table() {
        status = table_status::free;  // 设为空闲
        // 清空信息
        customer_name.clear();
        customer_phone.clear();
        reserved_people = 0;
        current_order.clear();
    }
void show() const {
        cout << setw(4) << id << "  "           
             << setw(8) << capacity << "人  "   
             << setw(15) << left << location << "  "  
             << setw(10) << left << get_status_string()  
             << "  ?" << fixed << setprecision(2) << setw(8) << get_current_bill() << "  ";
   if (status == table_status::occupied) {
            cout << get_occupied_minutes() << "分钟";  // 显示用餐时间
        } else {
            cout << "       ";  
        }
        cout << endl;  
        
        if (status == table_status::reserved) {
            cout << "  预订信息: " << get_reservation_info() << endl;

        }    
    }
};
void clear_screen() {
system("cls"); 
}
void print_header() {
    clear_screen();  // 先清屏
    cout << "\n========================================" << endl;
    cout << "      餐厅预订与管理系统" << endl;
    cout << "========================================\n" << endl;
}
void print_main_menu() {
    cout << "1. 查看餐桌状态" << endl;  
    cout << "2. 查看菜单" << endl;  
    cout << "3. 预订餐桌" << endl;  
    cout << "4. 占用餐桌" << endl;      
    cout << "5. 点餐" << endl;          
    cout << "6. 结账" << endl;          
    cout << "7. 查看统计" << endl;      
    cout << "8. 显示所有预订" << endl; 
    cout << "9. 清理餐桌" << endl;      
    cout << "0. 退出系统" << endl;     
    cout << "\n请选择操作 (0-9): ";   }
       system_clock::time_point get_future_time(int hours) {
    auto now = system_clock::now();  // 当前时间
    return now +std::chrono:: hours(hours);       // 当前时间 + 指定小时数

}
int main(){
vector<table> tables;
for(size_t i=0;i<table_locations.size();i++){
    int cap;
if (i < 5) {  // 前5个是大厅餐桌
            cap = (i % 2 == 0) ? 2 : 4;  
        } else if (i == 5) {
            cap = 6;  // 包厢a：6人
        } else if (i == 6) {
            cap = 8;  // 包厢b：8人
        } else if (i == 7) {
            cap = 4;  // 包厢c：4人
        } else if (i == 8) {
            cap = 4;  // 户外-露台：4人
        } else {
            cap = 2;  // 户外-花园：2人
        }
tables.emplace_back(i + 1, cap, table_locations[i]);
    }
vector
<menuitem> menu;  
    for (const auto& item_str : menu_items) {
        stringstream ss(item_str);
        string name, category, price_str;
getline(ss, name, ',');      
        getline(ss, price_str, ','); 
        getline(ss, category, ',');  
double price = stod(price_str);
menu.emplace_back(name, category, price);
}
double total_revenue = 0;
int choice;
while (true) { 
        print_header();      
        print_main_menu();   
        cin >> choice;       
switch (choice) {
            case 1: {  
                print_header();  
                cout << "\n==================== 餐桌状态 ====================" << endl;
                cout << "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout << "--------------------------------------------------------------" << endl;
for (const auto& t : tables) {
                    t.show();  
                }
cout << "\n按回车键继续...";
                cin.ignore();  
                cin.get();    
                break;     }    
case 2: {  // 查看菜单
                print_header();
                
                cout 
<< "\n==================== 餐厅菜单 ====================" << endl;
                cout 
<< "编号  菜品名称          类别        价格" << endl;
                cout 
<< "-----------------------------------------------" << endl;
                
                // 遍历显示每个菜品
                for (size_t i = 0; i < menu.size(); i++) {
                    cout << setw(4) << i + 1 << "  ";  // 显示编号（从1开始）
                    menu[i].show();  // 显示菜品信息
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
case 3: {  // 预订餐桌
                print_header();
                
                // 先显示餐桌状态
                cout << "\n==================== 餐桌状态 ====================" << endl;
                cout << "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout << "--------------------------------------------------------------" << endl;
                for (const auto& t : tables) {
                    t.show();
                }
                
                // 获取预订信息
                int table_id, people_count;
                string name, phone;
                
                cout << "\n请输入要预订的桌号: ";
                cin >> table_id;  // 读取桌号
                
                // 查找餐桌（线性搜索）
                table* target_table = nullptr;  // 目标餐桌指针，初始为空
                for (auto& t : tables) {  // 遍历所有餐桌
                    if (t.get_id() == table_id) {  // 找到编号匹配的
                        target_table = &t;  // 保存指针
                        break;  // 找到就退出循环
                    }
                }
                
                // 检查餐桌是否存在
                if (!target_table) {
                    cout << "桌号不存在！" << endl;
                } 
                // 检查是否可预订（状态必须为空闲）
                else if (target_table->get_status() != table_status::free) {
                    cout << "该餐桌不可预订！" << endl;
                } 
                // 可以预订，获取详细信息
                else {
                    cout << "请输入顾客姓名: ";
                    cin >> name;
                    cout << "请输入联系电话: ";
                    cin >> phone;
                    cout<< "请输入用餐人数: ";
                    cin >> people_count;
                    
                    // 检查人数是否超过容量
                    if (people_count > target_table->get_capacity()) {
                        cout << "人数超过餐桌容量！" << endl;
                    } else {
                        // 预订1小时后的时间
                        auto res_time = get_future_time(1);
                        
                        // 执行预订
                        if (target_table->reserve(name, phone, people_count, res_time)) {
                            cout << "\n预订成功！" << endl;
                        } else {
                            cout << "\n预订失败！" << endl;
                        }
                    }
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
case 4: {  // 占用餐桌
                print_header();
                
                // 显示餐桌状态
                cout 
<< "\n==================== 餐桌状态 ====================" << endl;
                cout 
<< "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout 
<< "--------------------------------------------------------------" << endl;
                for (const auto& t : tables) {
                    t
.show();
                }
                
                int table_id;
                cout 
<< "\n请输入要占用的桌号: ";
                cin 
>> table_id;
                
                // 查找餐桌
                table
* target_table = nullptr;
                for (auto& t : tables) {
                    if (t.get_id() == table_id) {
                        target_table 
= &t;
                        break;
                    }
                }
                
                // 执行占用
                if (target_table && target_table->occupy()) {
                    cout << "\n餐桌占用成功！可以开始点餐。" << endl;
                } else {
                    cout << "\n占用失败！请检查餐桌状态。" << endl;
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
case 5: {  // 点餐
                print_header();
                
                // 显示餐桌状态
                cout << "\n==================== 餐桌状态 ====================" << endl;
                cout << "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout << "--------------------------------------------------------------" << endl;
                for (const auto& t : tables) {
                    t.show();
                }
                
                int table_id;
                cout << "\n请输入要点餐的桌号: ";
                cin >> table_id;
                
                // 查找餐桌
                table* target_table = nullptr;
                for (auto& t : tables) {
                    if (t.get_id() == table_id) {
                        target_table = &t;
                        break;
                    }
                }
                
                // 检查：餐桌存在且为占用状态
                if (!target_table || target_table->get_status() != table_status::occupied) {
                    cout << "该餐桌不可点餐！" << endl;
                } else {
                    // 显示菜单
                    cout << "\n==================== 餐厅菜单 ====================" << endl;
                    cout << "编号  菜品名称          类别        价格" << endl;
                    cout << "-----------------------------------------------" << endl;
                    for (size_t i = 0; i < menu.size(); i++) {
                        cout << setw(4) << i + 1 << "  ";
                        menu[i].show();
                    }
                    
                    // 循环点餐
                    int menu_index, quantity;
                    char add_more;
                    string request;
                       do {
                        cout << "\n请输入菜品编号: ";
                        cin >> menu_index;
                        cout << "请输入数量: ";
                        cin >> quantity;
                        cout << "特殊要求（如无则直接回车）: ";
                        cin.ignore();  // 清除之前的换行符
                        getline(cin, request);  // 读取整行（可能包含空格）
                        
                        // 检查菜品编号有效性（1-13）
                        if (menu_index >= 1 && menu_index <=static_cast<int>(menu.size())) {
                            // 添加订单项
                            target_table->add_order_item(menu[menu_index - 1], quantity, request);
                            cout << "点餐成功！" << endl;
                        } else {
                            cout << "点餐失败！菜品编号无效！" << endl;
                        }
                        
                        // 询问是否继续
                        cout << "\n继续点餐(y/n): ";
                        cin >> add_more;
                    } while (add_more == 'y' || add_more == 'Y');
                    // 输入y或Y继续点餐
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
case 6: {  // 结账
                print_header();
                cout << "\n==================== 餐桌状态 ====================" << endl;
                cout << "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout << "--------------------------------------------------------------" << endl;
                for (const auto& t : tables) {
                    t.show();
                }
                
                int table_id;
                cout << "\n请输入要结账的桌号: ";
                cin >> table_id;
                // 查找餐桌
                table* target_table = nullptr;
                for (auto& t : tables) {
                    if (t.get_id() == table_id) {
                        target_table = &t;
                        break;
                    }
                }
                if (!target_table) {
                    cout << "桌号不存在！" << endl;
                } else {
                    double bill = target_table->checkout();
                    
                    if (bill > 0) { 
                        total_revenue += bill;  
                        cout << "\n结账成功！" << endl;
                        cout << "总金额: ?" << fixed << setprecision(2) << bill << endl;
                        cout << "感谢光临！" << endl;
                    } else {  
                        cout << "\n结账失败！请检查餐桌状态。" << endl;
                    }
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 7: {  
                print_header();
                int free_count = 0, reserved_count = 0, occupied_count = 0;
                
                for (const auto& t : tables) {
                    switch(t.get_status()) {
                        case table_status::free: free_count++; break;
                        case table_status::reserved: reserved_count++; break;
                        case table_status::occupied: occupied_count++; break;
                    }
                }
                // 显示统计结果
                cout << "\n==================== 餐厅统计 ====================" << endl;
                cout << "空闲餐桌: " << free_count << " 张" << endl;
                cout << "已预订餐桌: " << reserved_count << " 张" << endl;
                cout << "占用餐桌: " << occupied_count << " 张" << endl;
                cout << "今日总营业额: ?" << fixed << setprecision(2) << total_revenue << endl;
                cout << "==================================================" << endl;
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 8: {  // 显示所有预订
                print_header();
                
                cout << "\n==================== 所有预订 ====================" << endl;
                bool has_res = false;  // 是否有预订的标志
                
                // 遍历查找已预订的餐桌
                for (const auto& t : tables) {
                    if (t.get_status() == table_status::reserved) {
                        has_res = true;  // 发现预订
                        cout << "桌号 " << t.get_id() << ": ";
                        // 这里应该显示具体预订信息，但简化版没有实现
                        cout << endl;
                    }
                }
                
                // 没有预订的情况
                if (!has_res) {
                    cout << "暂无预订" << endl;
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 9: {  // 清理餐桌
                print_header();
                
                // 显示餐桌状态
                cout << "\n==================== 餐桌状态 ====================" << endl;
                cout << "桌号  容量      位置           状态        当前账单   用餐时间" << endl;
                cout << "--------------------------------------------------------------" << endl;
                for (const auto& t : tables) {
                    t.show();
                }
                
                int table_id;
                cout << "\n请输入要清理的桌号: ";
                cin >> table_id;
                
                // 查找餐桌
                table* target_table = nullptr;
                for (auto& t : tables) {
                    if (t.get_id() == table_id) {
                        target_table = &t;
                        break;
                    }
                }
                
                if (target_table) {
                    target_table->clear_table();  // 清理餐桌
                    cout << "餐桌清理完成！" << endl;
                } else {
                    cout << "桌号不存在！" << endl;
                }
                
                cout << "\n按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 0: {  
                print_header();
                cout << "感谢使用餐厅管理系统！" << endl;
                cout << "再见！" << endl;
                this_thread::sleep_for(chrono::seconds(2));
                return 0;  
            }
            
            default: { 
                cout << "无效选择，请重新输入！" << endl;
                this_thread::sleep_for(chrono::milliseconds(1000));
                break;  
            }
        }
    }
    
    return 0;  
}













































