#include<iostream>
#include<map>
#include<iomanip>
#include<cstdlib>
#include<vector>
#include<algorithm>
#include<fstream>

using namespace std;

class Student
{
public:
	//Student构造函数
	Student(long long id, string name, map<string, double>& score)
	{
		m_Id = id;
		m_Name = name;
		m_Score = score;
	}

	//外界访问学号接口
	long long int GetId()
	{
		return this->m_Id;
	}

	//外界访问姓名接口
	string GetName()
	{
		return this->m_Name;
	}

	//外界访问成绩接口
	map<string, double> GetScore()
	{
		map<string, double>m(m_Score);
		return m;
	}

	//姓名更改接口
	void Set_Name(string name)
	{
		m_Name = name;
	}

	//成绩更改接口
	void Set_Score(map<string, double>&m)
	{
		m_Score = m;
	}

	//计算总分
	double Sum_Score()
	{
		double sum = 0;
		for (map<string, double>::iterator it = m_Score.begin(); it != m_Score.end(); it++)//遍历map容器，计算总分
		{
			sum += it->second;
		}
		return sum;
	}

	//求平均分
	double Average_Score()
	{
		if (m_Score.size() == 0)//如果科目成绩为0，直接返回零，防止除零崩溃
			return 0;
		return Sum_Score() / m_Score.size();
	}

	//2、显示学生成绩
	void display()
	{
		cout << setw(15) << m_Id << "|"
			<< setw(8) << m_Name << "|";
		for (map<string, double>::iterator it = m_Score.begin(); it != m_Score.end(); it++)
		{
			cout << setw(8) << it->second << "|";
		}
		cout << setw(8) << this->Sum_Score() << "|"
			 << setw(8) << this->Average_Score() << endl;
	}

	//学生个人信息，私密
private:
	long long int m_Id;//学号
	string m_Name;//姓名
	map<string, double> m_Score;//用map容器存放科目与对应的成绩
};

void Function_Select(vector<Student>& stu);
static void Show_Header();
void Add_Student(vector<Student>& s);
void Menu();
void Show_Information(vector<Student> stu);
void Search_Menu();
void search(vector<Student>& s);
void search(vector<Student>& s, int);
void Continue_Add_student(vector<Student>& s, long long int id);
void Continue_Add_student(vector<Student>& s, string name);
void Delete_Or_Edit_Student(vector<Student>& s);
void Delete_Student(vector<Student>& s);
void NoFound_To_Add(vector<Student>& s,long long int id);
void Edit_Student(vector<Student>& s);
void Statistics(vector<Student> s);
void Get_Extremum(vector<Student> s, string subject);
void Save_To_File(vector<Student>& s);
void Load_From_File(vector<Student>& s);

static void Show_Header()
{
	cout << left;
	cout << setw(15) << "学号" << "|"
		<< setw(8) << "姓名" << "|"
		<< setw(8) << "语文" << "|"
		<< setw(8) << "数学" << "|"
		<< setw(8) << "英语" << "|"
		<< setw(8) << "总分" << "|"
		<< setw(8) << "平均分" << endl;
}

//菜单打印
void Menu()
{
	cout << "------学生成绩管理系统------" << endl;
	cout << "0、退出系统" << endl;
	cout << "1、添加学生信息" << endl;
	cout << "2、显示所有学生信息" << endl;
	cout << "3、查询学生" << endl;
	cout << "4、修改、删除学生" << endl;
	cout << "5、统计功能" << endl;
	cout << "请输入对应功能的序号:" << endl;
	cout << ">>";
}

//添加学生
void Add_Student(vector<Student>& s)
{
	int number = 0;//统计要输入几个学生

	cout << "请输入您要添加的学生数：" << endl;
	cout << ">>";

	while (1)
	{
		cout << ">>";
		cin >> number;
		if (cin.fail()) 
		{                     // 输入不是整数（如字母）
			cin.clear();                      // 清除错误标志
			cin.ignore(1024, '\n');           // 丢弃错误输入（最多1024字符或直到换行）
			cout << "输入无效，请重新输入" << endl;
			continue;
		}
		else if (number <= 0)
		{
			cout << "输入学生数无效！请重新输入" << endl;
			continue;
		}
		else
		{
			break;                            // 有效输入，退出循环
		}
	}

	long long int id = 0;//接受学号
	string name = "";//接受名字
	map<string, double>score;//存储科目以及对应成绩科目-》成绩


	for (int i = 0; i < number; i++)
	{
		cout << "正在输入第" << i + 1 << "位学生" << endl;
		//学号输入
		cout << "请输入学生学号：" << endl;
		while (1)
		{
			cout << ">>";
			cin >> id;
			if (cin.fail())
			{                     
				cin.clear();                    
				cin.ignore(1024, '\n');          
				cout << "输入无效，请输入一个正整数！" << endl;
				continue;
			}
			else if (id <= 0) 
			{
				cout << "输入学号无效！请输入正整数。" << endl;
				continue;
				
			}
			else
			{
				bool isExit = false;//假定没有重复id
				for (vector<Student>::iterator it = s.begin(); it != s.end(); it++)
				{
					if (it->GetId() == id)
					{
						isExit = true;
						cout << "输入学号重复，请重新输入：" << endl;
					}
				}
				if (!isExit)
				{
					break;
				}
			}
		}

		//姓名输入
		cout << "请输入学生姓名：" << endl;
		cout << ">>";
		cin >> name;

		//语文成绩输入
		cout << "请输入学号为" << id << "的学生的语文成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["语文"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请输入一个正整数！" << endl;
				continue;
			}
			else if (score["语文"]< 0 || score["语文"] > 150)
			{
				cout << "输入成绩无效！请重新输入" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		//数学成绩输入
		cout << "请输入学号为" << id << "的学生的数学成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["数学"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请输入一个正整数！" << endl;
				continue;
			}
			else if (score["数学"] < 0 || score["数学"] > 150)
			{
				cout << "输入成绩无效！请重新输入" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		//英语成绩输入
		cout << "请输入学号为" << id << "的学生的英语成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["英语"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请输入一个正整数！" << endl;
				continue;
			}
			else if (score["英语"] < 0 || score["英语"] > 150)
			{
				cout << "输入成绩无效！请重新输入" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		Student stu(id, name, score);//实例化一个学生，用于接受录入的学生信息
		//在所有信息都已经存入变量后再实例化stu

		s.push_back(stu);

		Save_To_File(s);
	}

	//学生信息添加完后，开始询问菜单

	cout << "学生信息输入完毕！" << endl;
	cout << "请选择接下来的操作：" << endl;
	cout << "0、退出系统" << endl;
	cout << "1、继续添加学生" << endl;
	cout << "2、查看学生信息" << endl;
	cout << "3、返回菜单" << endl;
	cout << ">>";

	int input = 0;
	while (1)
	{
		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请输入一个整数！" << endl;
			continue;
		}
		else if (input < 0 || input > 3)
		{
			cout << "输入选择无效！请重新输入" << endl;
			continue;

		}
		else
		{
			break;
		}
	}

	switch (input)
	{
	case 0:
		Save_To_File(s);
		system("pause");
		exit(0);
	case 1:
		system("cls");
		cout << "======添加学生信息界面======" << endl;
		Add_Student(s);
		break;       // Add_Student 递归，执行完返回 → 这里 break 跳出 switch → 函数结束 → 回到 Function_Select
	case 2:
		Show_Information(s);
		system("pause");
		system("cls");
		cout << "======查看学生信息界面======" << endl;
		break;       // 同上
	case 3:
		system("cls");
		break;       // 直接跳出 switch → 函数结束 → 回到 Function_Select
	}
}

//这里引用传参是为了节省空间，如果不加引用，值拷贝的话倘若基数过大，空间占用严重
//既然引用传参了，就有stu内数据被误更改的可能，因此加上const阻止stu内的值被误更改
//想法很美好，现实很骨感，这里加上const,迭代器就要const，但是it调用的display不是const成员函数，
//接下来就导致Sum_Score() 和 Average_Score()也必须是const, 还有m_Score也得是const, 不现实，这个问题待解决

//显示学生信息的比较的二元谓词
class My_Compare_By_Id
{
public:
	bool operator()(Student stu1, Student stu2) const
	{
		return stu1.GetId() > stu2.GetId();
	}
};

//信息展示
void Show_Information(vector<Student> stu)
{
	Show_Header();
	sort(stu.begin(), stu.end(), My_Compare_By_Id());//展示信息从大到小展示
	for (vector<Student>::iterator it = stu.begin(); it != stu.end(); it++)//学生信息存储在vector容器中，直接通过迭代器寻找每个学生，调用其display即可
	{
		it->display();
	}
	cout << "即将返回菜单界面" << endl;
	system("pause");
	system("cls");
}

//查找菜单
void Search_Menu()
{
	cout << "++++++++++查询方式+++++++++" << endl;
	cout << "1.学号查询(推荐) 2.姓名查询" << endl;
	cout << "请选择您的查询方式：" << endl;
	cout << ">>";
}

//学号未找到时添加学生
void Continue_Add_student(vector<Student>& s, long long int id)
{
	cout << "是否前往添加该学生" << endl;
	cout << "0、否  1、是" << endl;
	cout << "请选择>>";
	int input = 0;

	while (1)
	{
		cin >> input;
		if (cin.fail()) 
		{                     
			cin.clear();                      
			cin.ignore(1024, '\n');           
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (input != 0 && input != 1)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}

		switch (input)
		{
		case 0://选择否，自动会回到菜单界面
			return;
		case 1:
			//Add_Student(s);//选择是，跳转到添加学生界面
			string name = "";//接受名字
			map<string, double>score;//存储科目以及对应成绩科目-》成绩

			//姓名输入
			cout << "请输入学生姓名：" << endl;
			cout << ">>";
			cin >> name;

			//语文成绩输入
			cout << "请输入学号为" << id << "的学生的语文成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["语文"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请输入一个正整数！" << endl;
					continue;
				}
				else if (score["语文"] < 0 || score["语文"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			//数学成绩输入
			cout << "请输入学号为" << id << "的学生的数学成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["数学"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请输入一个正整数！" << endl;
					continue;
				}
				else if (score["数学"] < 0 || score["数学"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			//英语成绩输入
			cout << "请输入学号为" << id << "的学生的英语成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["英语"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请输入一个正整数！" << endl;
					continue;
				}
				else if (score["英语"] < 0 || score["英语"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			Student stu(id, name, score);//实例化一个学生，用于接受录入的学生信息
			//在所有信息都已经存入变量后再实例化stu

			s.push_back(stu);
			Save_To_File(s);
			return;
		}
	}
}

//姓名未查找到时添加学生
void Continue_Add_student(vector<Student>& s, string name)
{
	cout << "是否前往添加该学生" << endl;
	cout << "0、否  1、是" << endl;
	cout << "请选择>>";
	int input = 0;

	while (1)
	{
		cin >> input;
		if (cin.fail()) 
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入" << endl;
			continue;
		}
		else if (input != 0 && input != 1) 
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}

		switch (input)
		{
		case 0://选择否，自动会回到菜单界面
			return;
		case 1:
			//Add_Student(s);//选择是，跳转到添加学生界面
			long long int id = 0;
			map<string, double>score;//存储科目以及对应成绩科目-》成绩

			//学号输入
			cout << "请输入学生学号：" << endl;
			while (1)
			{
				cout << ">>";
				cin >> id;
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请重新输入" << endl;
					continue;
				}
				else if (id <= 0)
				{
					cout << "输入选择无效！请重新输入：" << endl;
					continue;
				}
				else
				{
					bool isExit = false;//假定没有重复id
					for (vector<Student>::iterator it = s.begin(); it != s.end(); it++)
					{
						if (it->GetId() == id)
						{
							isExit = true;
							cout << "输入学号重复，请重新输入：" << endl;
						}
					}
					if (!isExit)
					{
						break;
					}
				}
			}

			//语文成绩输入
			cout << "请输入学号为" << id << "的学生的语文成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["语文"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请重新输入" << endl;
					continue;
				}
				else if (score["语文"] < 0 || score["语文"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			//数学成绩输入
			cout << "请输入学号为" << id << "的学生的数学成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["数学"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请重新输入" << endl;
					continue;
				}
				else if (score["数学"] < 0 || score["数学"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			//英语成绩输入
			cout << "请输入学号为" << id << "的学生的英语成绩（0-150）" << endl;
			while (1)
			{
				cout << ">>";
				cin >> score["英语"];
				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1024, '\n');
					cout << "输入无效，请重新输入" << endl;
					continue;
				}
				else if (score["英语"] < 0 || score["英语"] > 150)
				{
					cout << "输入成绩无效！请重新输入" << endl;
					continue;
				}
				else
				{
					break;
				}
			}

			Student stu(id, name, score);//实例化一个学生，用于接受录入的学生信息
			//在所有信息都已经存入变量后再实例化stu

			s.push_back(stu);
			Save_To_File(s);
			return;
		}
	}
}

//学号查询
void search(vector<Student>& s)
{

	long long int id = 0;
	while (1)
	{
		bool found = false;//用于标记是否找到学生

		cout << "请输入要查询学生的学号：" << endl;
		cout << ">>";

		while (1)
		{
			cout << ">>";
			cin >> id;
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请重新输入！" << endl;
				continue;
			}
			else if (id <= 0)
			{
				cout << "输入选择无效！请重新输入：" << endl;
				continue;
			}
			else
			{
				break;
			}
		}
		vector<Student>::iterator it = s.begin();
		for (it = s.begin(); it != s.end(); it++)
		{
			if (it->GetId() == id)
			{
				found = true;
				Show_Header();
				it->display();
				return;
			}
		}
		if (!found)
		{
			cout << "抱歉，系统内并未存在学号为" << id << "的学生的信息" << endl;
			Continue_Add_student(s, id);
			return;
		}
	}
}

//姓名查询
void search(vector<Student>& s, int)
{

	string name = "";
	while (1)
	{
		bool flag = false;

		cout << "请输入要查询学生的姓名：" << endl;
		cout << ">>";
		cin >> name;
		vector<Student>::iterator it = s.begin();
		for (it = s.begin(); it != s.end(); it++)
		{
			if (it->GetName() == name)
			{
				flag = true;
				Show_Header();
				it->display();
			}
		}
		if (!flag)
		{
			cout << "抱歉，系统内并未存在姓名为" << name << "的学生的信息" << endl;
			Continue_Add_student(s, name);
			return;
		}
		else
		{
			return;
		}
	}
}

//学生信息查询接口
void Search_Student(vector<Student>& s)
{
	bool flag = true;
	int input = 0;

	while (flag)
	{
		Search_Menu();
		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (input != 1 && input != 2)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}
		flag = false;
		switch (input)
		{
		case 1:
			search(s);
			system("pause");
			system("cls");
			break;
		case 2:
			search(s, 1);//函数重载，传入的1为标志，若search函数传入1则调用姓名查询，否则使用学号查询
			system("pause");
			system("cls");
			break;
		}
	}
}

//删除、修改学生信息接口
void Delete_Or_Edit_Student(vector<Student>& s)
{
	cout << "-------功能选择-------" << endl;
	cout << "1、删除学生 2、修改信息" << endl;
	cout << "请输入您的选择：" << endl;
	cout << ">>";
	
	int input = 0;
	while (1)
	{
		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (input != 1 && input != 2)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}
		else
		{
			break;
		}
	}
	switch (input)
	{
	case 1:
		Delete_Student(s);
		break;
	case 2:
		Edit_Student(s);
		break;
	}
}

//删除学生
void Delete_Student(vector<Student>& s)
{
	cout << "请输入要删除学生学号：" << endl;
	cout << ">>";
	
	bool flag = false;
	long long int id = 0;
	while (1)
	{
		cin >> id;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (id <= 0)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}
		else
		{
			vector<Student>::iterator it = s.begin();
			for (it = s.begin(); it != s.end();)
			{
				if (it->GetId() == id)
				{
					flag = true;
					it = s.erase(it);
					Save_To_File(s);
					cout << "已删除学号为" << id << "的学生" << endl;
					return;
				}
				else
				{
					it++;
				}
			}
			if (!flag)
			{
				cout << "未查找到该学生" << endl;
				cout << "即将回到开始菜单" << endl;
				system("pause");
				system("cls");
				return;
			}
		}
	}

}

//修改信息
void Edit_Student(vector<Student>& s)
{
	cout << "请输入要修改学生的学号" << endl;
	cout << ">>";

	bool flag = false;
	long long int id = 0;
	string name = "";
	map<string, double>m;
	while (1)
	{
		cin >> id;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (id <= 0)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}
		else
		{
			vector<Student>::iterator it = s.begin();

			for (it = s.begin(); it != s.end();it++)
			{
				if (it->GetId() == id)
				{
					flag = true;
					cout << "请输入姓名：" << endl;
					cin >> name;
					it->Set_Name(name);

					cout << "请输入语文成绩：" << endl;
					while (1)
					{
						cout << ">>";
						cin >> m["语文"];
						if (cin.fail())
						{
							cin.clear();
							cin.ignore(1024, '\n');
							cout << "输入无效，请重新输入！" << endl;
							continue;
						}
						else if (m["语文"] < 0 || m["语文"] > 150)
						{
							cout << "输入选择无效！请重新输入：" << endl;
							continue;
						}
						else
						{
							break;
						}
					}
					
					cout << "请输入数学成绩：" << endl;
					while (1)
					{
						cout << ">>";
						cin >> m["数学"];
						if (cin.fail())
						{
							cin.clear();
							cin.ignore(1024, '\n');
							cout << "输入无效，请重新输入！" << endl;
							continue;
						}
						else if (m["数学"] < 0 || m["数学"] > 150)
						{
							cout << "输入选择无效！请重新输入：" << endl;
							continue;
						}
						else
						{
							break;
						}
					}

					cout << "请输入英语成绩：" << endl;
					while (1)
					{
						cout << ">>";
						cin >> m["英语"];
						if (cin.fail())
						{
							cin.clear();
							cin.ignore(1024, '\n');
							cout << "输入无效，请重新输入！" << endl;
							continue;
						}
						else if (m["英语"] < 0 || m["英语"] > 150)
						{
							cout << "输入选择无效！请重新输入：" << endl;
							continue;
						}
						else
						{
							break;
						}
					}
					
					it->Set_Score(m);

					Save_To_File(s);

					cout << "修改完成！" << endl;
					cout << "添加成功，下面将查看该学生信息" << endl;
					Show_Header();
					it->display();

					cout << "即将回到开始菜单" << endl;
					system("pause");
					system("cls");

					return;
				}
			}
			if (!flag)
			{
				NoFound_To_Add(s, id);
				return;
			}
		}
	}
	
}

//未发现学生，再添加
void NoFound_To_Add(vector<Student>& s,long long int id)
{
	cout << "未查找到学号为" << id << "的学生" << endl;
	cout << "请选择是否前往添加学生：" << endl;
	cout << "0、否 1、是" << endl;
	cout << "请输入：" << endl;

	int input = 0;
	while (1)
	{
		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (input != 0 && input != 1)
		{
			cout << "输入选择无效！请重新输入：" << endl;
			continue;
		}
		else
		{
			break;
		}
	}
	switch (input)
	{
	case 0:
		cout << "即将回到开始菜单" << endl;
		system("pause");
		system("cls");
		break;
	case 1:
		string name = "";//接受名字
		map<string, double>score;//存储科目以及对应成绩科目-》成绩

		//姓名输入
		cout << "请输入学生姓名：" << endl;
		cout << ">>";
		cin >> name;

		//语文成绩输入
		cout << "请输入学号为" << id << "的学生的语文成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["语文"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请重新输入！" << endl;
				continue;
			}
			else if (score["语文"] < 0 || score["语文"] > 150)
			{
				cout << "输入选择无效！请重新输入：" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		//数学成绩输入
		cout << "请输入学号为" << id << "的学生的数学成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["数学"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请重新输入！" << endl;
				continue;
			}
			else if (score["数学"] < 0 || score["数学"] > 150)
			{
				cout << "输入选择无效！请重新输入：" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		//英语成绩输入
		cout << "请输入学号为" << id << "的学生的英语成绩（0-150）" << endl;
		while (1)
		{
			cout << ">>";
			cin >> score["英语"];
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1024, '\n');
				cout << "输入无效，请重新输入！" << endl;
				continue;
			}
			else if (score["英语"] < 0 || score["英语"] > 150)
			{
				cout << "输入选择无效！请重新输入：" << endl;
				continue;
			}
			else
			{
				break;
			}
		}

		Student stu(id, name, score);//实例化一个学生，用于接受录入的学生信息
		//在所有信息都已经存入变量后再实例化stu

		s.push_back(stu);

		Save_To_File(s);

		cout << "添加成功，下面将查看该学生信息" << endl;
		Show_Header();
		stu.display();
		cout << "即将回到开始菜单" << endl;
		system("pause");
		system("cls");

		break;
	}
}

//统计功能
void Statistics(vector<Student> s)
{
	cout << "以下是学生的统计信息" << endl;
	cout << "学生总数：" << s.size() << endl;
	if (s.size() != 0)
	{
		cout << "【语文】" << endl;
		Get_Extremum(s, "语文");

		cout << "【数学】" << endl;
		Get_Extremum(s, "数学");

		cout << "【英语】" << endl;
		Get_Extremum(s, "英语");
	}
	else
	{
		cout << "学生总数为0，无其他详细信息！" << endl;
	}
	
}

//求统计的数据
void Get_Extremum(vector<Student> s,string subject)
{
	if (s.empty())
	{
		return;
	}
	vector<Student>::iterator it = s.begin();
	double max = it->GetScore()[subject];
	double min = it->GetScore()[subject];
	double sum = 0;
	int Fail_count = 0;//用于记录不及格人数
	int Good_count = 0;//用于记录优秀人数
	for (; it != s.end(); it++)
	{
		//求和以便于求平均分
		sum += it->GetScore()[subject];


		if (it->GetScore()[subject] > max)
		{
			//求最高分
			max = it->GetScore()[subject];
		}
		else if(it->GetScore()[subject] < min)
		{
			//求最低分
			min = it->GetScore()[subject];
		}

		if (it->GetScore()[subject] < 90)
		{
			Fail_count++;
		}
		if (it->GetScore()[subject] >= 120)
		{
			Good_count++;
		}

	}
	cout << "平均分：" <<  sum / s.size() << endl;
	cout << "最高分：" << max << endl;
	cout << "最低分：" << min << endl;
	cout << "不及格人数：" << Fail_count << endl;
	cout << "优秀人数：" << Good_count << endl;
	cout << "及格率：" << ((double)(s.size() - Fail_count) / s.size()) * 100 << "%" << endl;
	cout << "优秀率:" << ((double)Good_count / s.size()) * 100 << "%" << endl;
}

//文件持久化
//保存
void Save_To_File(vector<Student>& s)
{
	ofstream ofs("students.txt", ios::out);
	if (!ofs.is_open())
	{
		cout << "文件打开失败！" << endl;
		return;
	}

	for (vector<Student>::iterator it = s.begin(); it != s.end(); it++)
	{
		ofs << it->GetId() << " " << it->GetName() << " ";
		map<string, double> score = it->GetScore();
		ofs << score.size() << " ";
		for (map<string, double>::iterator mit = score.begin(); mit != score.end(); mit++)
		{
			ofs << mit->first << " " << mit->second << " ";
		}
		ofs << endl;
	}

	ofs.close();
}

//加载
void Load_From_File(vector<Student>& s)
{
	ifstream ifs("students.txt", ios::in);
	if (!ifs.is_open())
	{
		return;  // 首次运行没有文件是正常的
	}

	s.clear();
	long long int id;
	string name;
	int subjectCount;

	while (ifs >> id >> name >> subjectCount)
	{
		map<string, double> score;
		string subject;
		double grade;
		for (int i = 0; i < subjectCount; i++)
		{
			ifs >> subject >> grade;
			score[subject] = grade;
		}
		Student stu(id, name, score);
		s.push_back(stu);
	}

	ifs.close();
}

//开始菜单
void Function_Select(vector<Student>& stu)
{
	int input = 0;//用于接受用户选择的功能
	while (1)
	{
		//菜单输出
		Menu();

		cin >> input;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1024, '\n');
			cout << "输入无效，请重新输入！" << endl;
			continue;
		}
		else if (input < 0 || input > 5)
		{
			system("cls");
			cout << "无对应选项，请重新输入：" << endl;
			Menu();
			cout << ">>";
			continue;
		}

		switch (input)
		{
		case 0:
			Save_To_File(stu);
			cout << "数据已保存，感谢使用，再见！" << endl;
			return;
		case 1:
			system("cls");
			cout << "======添加学生信息界面======" << endl;
			Add_Student(stu);
			break;
		case 2:
			system("cls");
			cout << "======显示所有学生信息界面======" << endl;
			Show_Information(stu);
			break;
		case 3:
			system("cls");
			cout << "======查询学生信息界面======" << endl;
			Search_Student(stu);
			break;
		case 4:
			system("cls");
			cout << "======修改、删除学生界面======" << endl;
			Delete_Or_Edit_Student(stu);
			break;
		case 5:
			system("cls");
			cout << "======统计功能页面======" << endl;
			Statistics(stu);
			break;
		}
	}
}

int main()
{
	vector<Student>stu;//创建vector容器存放学生数据

	Load_From_File(stu);//从文件中加载数据

	Function_Select(stu);

	system("pause");
	return 0;
}