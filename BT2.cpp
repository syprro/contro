#include <iostream>
#include <conio.h>
#include <cstring>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <Windows.h>
#define MAX 100
using namespace std;
string mn_chinh[] = {
	"CHƯƠNG TRÌNH TUYỂN DỤNG CỦA CÔNG TY X",
	"Xem danh sách thông tin công việc",
	"Sắp xếp thông tin công việc",
	"Tìm kiếm thông tin công việc",
	"Thêm thông tin công việc",
	"Xóa thông tin công việc",
	"Sửa thông tin công việc",
	"Ghi danh sách ra file",
	"Kết thúc chương trình!."
};
string mn_sapxep[] = {
	"=== SẮP XẾP THÔNG TIN CÔNG VIỆC ===",
	"Sắp xếp theo STT",
	"Sắp xếp theo Tên công việc",
	"Sắp xếp theo Ngày hạn nộp",
	"Sắp xếp theo Số lượng",
	"Sắp xếp theo Mức lương",
	"Quay lại menu chính"
};
string mn_lcsx[] = {
	"=== LỰA CHỌN PHƯƠNG PHÁP SẮP XẾP ===",
	"Bubble Sort",
	"Selection Sort",
	"Interchange Sort",
	"Quay lại"
};
string mn_tk[] = {
	"=== TÌM KIẾM THÔNG TIN CÔNG VIỆC ===",
	"Tìm theo STT",
	"Tìm theo Tên công việc",
	"Tìm theo Ngày hạn nộp",
	"Tìm theo Số lượng",
	"Tìm theo Mức lương",
	"Quay lại menu chính"
};
string mn_them[] = {
	"=== THÊM THÔNG TIN CÔNG VIỆC ===",
	"Thêm vào đầu danh sách",
	"Thêm vào cuối danh sách",
	"Thêm sau một vị trí (theo STT)",
	"Quay trở lại menu chính"
};
string mn_xoa[] = {
	"=== XÓA THÔNG TIN CÔNG VIỆC ===",
	"Xóa đầu danh sách",
	"Xóa cuối danh sách",
	"Xóa theo STT",
	"Xóa sau một STT",
	"Xóa toàn bộ danh sách",
	"Quay lại menu chính"
};
string mn_sua[] = {
	"=== SỬA THÔNG TIN CÔNG VIỆC ===",
	"Sửa tên công việc",
	"Sửa ngày hạn nộp",
	"Sửa số lượng",
	"Sửa mức lương",
	"Sửa tất cả thông tin",
	"Quay lại"
};
void gotoxy(int x, int y)
{
	COORD toado;
	toado.X = x;
	toado.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), toado);
}
struct TuyenDung
{
	char stt[4];
	char tenCV[50];
	char ngay[3], thang[3], nam[3];
	int soluong;
	float luong;
};
struct Node
{
	TuyenDung info;
	Node* next;
};
typedef Node* pNode;
struct Linklist
{
	pNode Head, Tail;
};
void Initial(Linklist& l)
{
	l.Head = l.Tail = nullptr;
}
int IsEmpty(Linklist l)
{
	if (l.Head == nullptr) return 1;
	else return 0;
}
pNode CreateNode(TuyenDung x)
{
	pNode p = new Node;
	if (!p)
	{
		cout << "\nKhông thể cấp phát bộ nhớ!";
		return nullptr;
	}
	p->info = x;
	p->next = nullptr;
	return p;
}
int ReadFile(string filename, TuyenDung td[], int& sl)
{
	fstream file(filename.c_str());
	if (!file.is_open())
	{
		cout << "\nKhông thể mở file!";
		return 0;
	}
	string line;
	int i = 0;
	while (getline(file, line) && i < MAX)
	{
		stringstream ss(line);
		ss.getline(td[i].stt, 4, ',');
		ss.getline(td[i].tenCV, 50, ',');
		ss.getline(td[i].ngay, 3, '/');
		ss.getline(td[i].thang, 3, '/');
		ss.getline(td[i].nam, 3, ',');
		ss >> td[i].soluong;
		ss >> td[i].luong;
		i++;
	}
	sl = i;
	file.close();
	return 1;
}
void NhapCV(TuyenDung& x)
{
	cout << "Nhập STT: ";
	cin.getline(x.stt, 4);
	cout << "Nhập tên công việc: ";
	cin.getline(x.tenCV, 50);
	cout << "Nhập ngày: ";
	cin.getline(x.ngay, 3);
	cout << "Nhập tháng: ";
	cin.getline(x.thang, 3);
	cout << "Nhập năm: ";
	cin.getline(x.nam, 5);
	cout << "Nhập số lượng: ";
	cin >> x.soluong;
	cout << "Nhập mức lương: ";
	cin >> x.luong;
	cin.ignore(1000, '\n');
}
void InMenu(string mn[], int len)
{
	cout << mn[0] << endl;
	for (int i = 1; i < len; i++)
	{
		cout << i << "." << mn[i] << endl;
	}
}
void InDS(TuyenDung ds[], int sl, int vt = -1)
{
	int cot = 0;
	int dong = 1;
	gotoxy(cot, dong);       cout << "STT";
	gotoxy(cot + 8, dong);   cout << "TÊN CÔNG VIỆC";
	gotoxy(cot + 33, dong);  cout << "HẠN NỘP";
	gotoxy(cot + 47, dong);  cout << "SỐ LƯỢNG";
	gotoxy(cot + 62, dong);  cout << "MỨC LƯƠNG";
	if (vt == -1) {
		for (int i = 0; i < sl; i++)
		{
			dong = i + 3;
			gotoxy(cot, dong);        cout << ds[i].stt;
			gotoxy(cot + 8, dong);    cout << ds[i].tenCV;
			gotoxy(cot + 33, dong);   cout << ds[i].ngay << "/" << ds[i].thang << "/" << ds[i].nam;
			gotoxy(cot + 50, dong);   cout << ds[i].soluong;
			gotoxy(cot + 64, dong);   cout << ds[i].luong;
		}
	}
	else
	{
		dong = 3;
		gotoxy(cot, dong);        cout << ds[vt].stt;
		gotoxy(cot + 8, dong);    cout << ds[vt].tenCV;
		gotoxy(cot + 33, dong);   cout << ds[vt].ngay << "/" << ds[vt].thang << "/" << ds[vt].nam;
		gotoxy(cot + 50, dong);   cout << ds[vt].soluong;
		gotoxy(cot + 64, dong);   cout << ds[vt].luong;
	}
}
void PrintList(Linklist l)
{
	int cot = 0;
	int dong = 1;
	gotoxy(cot, dong);       cout << "STT";
	gotoxy(cot + 8, dong);   cout << "TÊN CÔNG VIỆC";
	gotoxy(cot + 33, dong);  cout << "HẠN NỘP";
	gotoxy(cot + 47, dong);  cout << "SỐ LƯỢNG";
	gotoxy(cot + 62, dong);  cout << "MỨC LƯƠNG";
	pNode p = l.Head;
	int i = 0;
	while (p != NULL)
	{
		dong = i + 3;
		gotoxy(cot, dong);
		cout << p->info.stt;
		gotoxy(cot + 8, dong);
		cout << p->info.tenCV;
		gotoxy(cot + 33, dong);
		cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
		gotoxy(cot + 50, dong);
		cout << p->info.soluong;
		gotoxy(cot + 64, dong);
		cout << p->info.luong;
		p = p->next;
		i++;
	}
}
pNode Search(Linklist l, char x[])
{
	pNode p = l.Head;
	while (p != NULL)
	{
		if (strcmp(p->info.stt, x) == 0)
			return p;
		else p = p->next;
	}
	return NULL;
}
pNode TimTheoTenCV(Linklist l, char ten[]) 
{
	pNode p = l.Head;
	while (p != NULL) {
		if (strcmp(p->info.tenCV, ten) == 0) return p;
		p = p->next;
	}
	return NULL;
}
pNode TimTheoHanNop(Linklist l, char hannop[]) 
{ 
	pNode p = l.Head;
	while (p != NULL) {
		char temp[10];
		strcpy_s(temp, p->info.nam);
		strcat_s(temp, p->info.thang);
		strcat_s(temp, p->info.ngay);
		if (strcmp(temp, hannop) == 0) return p;
		p = p->next;
	}
	return NULL;
}
pNode TimTheoSoLuong(Linklist l, int soluong) 
{
	pNode p = l.Head;
	while (p != NULL) {
		if (p->info.soluong == soluong) return p;
		p = p->next;
	}
	return NULL;
}
pNode TimTheoLuong(Linklist l, float luong) 
{
	pNode p = l.Head;
	while (p != NULL) {
		if (p->info.luong == luong) return p;
		p = p->next;
	}
	return NULL;
}
int DemKetQuaSTT(Linklist l, char stt[]) 
{
	int dem = 0;
	pNode p = l.Head;
	while (p != NULL) {
		if (strcmp(p->info.stt, stt) == 0) dem++;
		p = p->next;
	}
	return dem;
}
int DemKetQuaTenCV(Linklist l, char ten[]) 
{
	int dem = 0;
	pNode p = l.Head;
	while (p != NULL) {
		if (strcmp(p->info.tenCV, ten) == 0) dem++;
		p = p->next;
	}
	return dem;
}
int DemKetQuaHanNop(Linklist l, char hannop[]) 
{
	int dem = 0;
	pNode p = l.Head;
	while (p != NULL) {
		char temp[10];
		strcpy_s(temp, p->info.nam);
		strcat_s(temp, p->info.thang);
		strcat_s(temp, p->info.ngay);
		if (strcmp(temp, hannop) == 0) dem++;
		p = p->next;
	}
	return dem;
}
int DemKetQuaSoLuong(Linklist l, int soluong) 
{
	int dem = 0;
	pNode p = l.Head;
	while (p != NULL) {
		if (p->info.soluong == soluong) dem++;
		p = p->next;
	}
	return dem;
}
int DemKetQuaLuong(Linklist l, float luong) 
{
	int dem = 0;
	pNode p = l.Head;
	while (p != NULL) {
		if (p->info.luong == luong) dem++;
		p = p->next;
	}
	return dem;
}
void InTatCaKetQuaSTT(Linklist l, char stt[]) 
{
	pNode p = l.Head;
	int i = 0;
	while (p != NULL) {
		if (strcmp(p->info.stt, stt) == 0) {
			int dong = i + 4;
			gotoxy(0, dong); cout << p->info.stt;
			gotoxy(8, dong); cout << p->info.tenCV;
			gotoxy(33, dong); cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
			gotoxy(50, dong); cout << p->info.soluong;
			gotoxy(64, dong); cout << p->info.luong;
			i++;
		}
		p = p->next;
	}
}

void InTatCaKetQuaTenCV(Linklist l, char ten[]) 
{
	pNode p = l.Head;
	int i = 0;
	while (p != NULL) {
		if (strcmp(p->info.tenCV, ten) == 0) {
			int dong = i + 4;
			gotoxy(0, dong); cout << p->info.stt;
			gotoxy(8, dong); cout << p->info.tenCV;
			gotoxy(33, dong); cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
			gotoxy(50, dong); cout << p->info.soluong;
			gotoxy(64, dong); cout << p->info.luong;
			i++;
		}
		p = p->next;
	}
}

void InTatCaKetQuaHanNop(Linklist l, char hannop[]) 
{
	pNode p = l.Head;
	int i = 0;
	while (p != NULL) {
		char temp[10];
		strcpy_s(temp, p->info.nam);
		strcat_s(temp, p->info.thang);
		strcat_s(temp, p->info.ngay);
		if (strcmp(temp, hannop) == 0) {
			int dong = i + 4;
			gotoxy(0, dong); cout << p->info.stt;
			gotoxy(8, dong); cout << p->info.tenCV;
			gotoxy(33, dong); cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
			gotoxy(50, dong); cout << p->info.soluong;
			gotoxy(64, dong); cout << p->info.luong;
			i++;
		}
		p = p->next;
	}
}

void InTatCaKetQuaSoLuong(Linklist l, int soluong) 
{
	pNode p = l.Head;
	int i = 0;
	while (p != NULL) {
		if (p->info.soluong == soluong) {
			int dong = i + 4;
			gotoxy(0, dong); cout << p->info.stt;
			gotoxy(8, dong); cout << p->info.tenCV;
			gotoxy(33, dong); cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
			gotoxy(50, dong); cout << p->info.soluong;
			gotoxy(64, dong); cout << p->info.luong;
			i++;
		}
		p = p->next;
	}
}

void InTatCaKetQuaLuong(Linklist l, float luong) 
{
	pNode p = l.Head;
	int i = 0;
	while (p != NULL) {
		if (p->info.luong == luong) {
			int dong = i + 4;
			gotoxy(0, dong); cout << p->info.stt;
			gotoxy(8, dong); cout << p->info.tenCV;
			gotoxy(33, dong); cout << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam;
			gotoxy(50, dong); cout << p->info.soluong;
			gotoxy(64, dong); cout << p->info.luong;
			i++;
		}
		p = p->next;
	}
}
//Thêm
void AddtoHead(Linklist& l, TuyenDung x)
{
	pNode p = CreateNode(x);
	if (!p)
		return;

	if (IsEmpty(l))
	{
		l.Head = l.Tail = p;
	}
	else
	{
		p->next = l.Head;
		l.Head = p;
	}
}
void AddtoTail(Linklist& l, TuyenDung x)
{
	pNode p = CreateNode(x);
	if (!p) return;

	if (IsEmpty(l))
	{
		l.Head = l.Tail = p;
	}
	else
	{
		l.Tail->next = p;
		l.Tail = p;
	}
}
void AddafterQ(Linklist& l, char qs[], TuyenDung x)
{
	pNode q = Search(l, qs);  
	if (q == NULL)
	{
		cout << "\nKhông tìm thấy số thứ tự để chèn!";
		return;
	}
	pNode p = CreateNode(x);
	if (!p) return;
	p->next = q->next;
	q->next = p;
	if (q == l.Tail)
		l.Tail = p;
}
void DeleteFirst(Linklist& l)
{
	if (IsEmpty(l)) {
		cout << "\nDanh sách rỗng!";
		return;
	}
	pNode p = l.Head;
	l.Head = l.Head->next;
	delete p;  
	cout << "\nĐã xóa node đầu!";
}
void DeleteEnd(Linklist& l)
{
	if (IsEmpty(l)) {
		cout << "\nDanh sách rỗng!"; 
		return;
	}
	if (l.Head == l.Tail) {
		delete l.Head; 
		l.Head = l.Tail = nullptr;
		cout << "\nĐã xóa node cuối!"; 
		return;
	}
	pNode p = l.Head;
	while (p->next != l.Tail) p = p->next;
	delete l.Tail;
	l.Tail = p;
	p->next = nullptr;
	cout << "\nĐã xóa node cuối!";
}
void DeleteAfterSTT(Linklist& l, char stt[])
{
	if (IsEmpty(l) || l.Head == l.Tail) {  
		cout << "\nDanh sách không đủ phần tử để xóa!";
		return;
	}
	pNode q = Search(l, stt);
	if (q == nullptr || q == l.Tail) {    
		cout << "\nKhông tìm thấy STT " << stt << " hoặc là node cuối!";
		return;
	}
	pNode p = q->next;
	q->next = p->next;
	if (p == l.Tail) l.Tail = q;
	delete p;
	cout << "\nĐã xóa node sau " << stt << " thành công!";
}
void DeleteTheoSTT(Linklist& l, char stt[])
{
	if (IsEmpty(l)) {
		cout << "\nDanh sách rỗng!"; return;
	}
	pNode q = Search(l, stt);
	if (q == nullptr) {
		cout << "\nKhông tìm thấy STT " << stt << "!"; return;
	}
	if (q == l.Head) {
		l.Head = l.Head->next;
		if (l.Head == nullptr) l.Tail = nullptr;
		delete q;
		cout << "\nĐã xóa STT: " << stt << " (dau danh sach)!";
		return;
	}
	if (q == l.Tail) {
		pNode g = l.Head;         
		while (g->next != q) g = g->next;
		g->next = nullptr;
		l.Tail = g;
		delete q;
		cout << "\nĐã xóa STT: " << stt << " (cuoi danh sach)!";
		return;
	}
	pNode g = l.Head;           
	while (g->next != q) g = g->next;
	g->next = q->next;
	delete q;
	cout << "\nĐã xóa STT: " << stt << " !";
}
void DeleteALL(Linklist& l)
{
	pNode p = l.Head, temp;
	while (p != nullptr)
	{
		temp = p;
		p = p->next;
		delete temp;
	}
	l.Head = l.Tail = nullptr;
}
void SuaChiTiet(Linklist& l, char stt[], int luaChon)
{
	pNode q = Search(l, stt);
	if (!q) {
		cout << "\nKhông tìm thấy: " << stt << "!";
		return;
	}

	switch (luaChon) {
	case 1: {
		cout << "\nTên hiện tại: " << q->info.tenCV << endl;
		cout << "Tên mới: ";
		cin.sync();  
		cin.getline(q->info.tenCV, 50);
		break;
	}
	case 2: {
		cout << "\nHạn nộp: " << q->info.ngay << "/" << q->info.thang << "/" << q->info.nam << endl;
		cin.sync();
		cout << "Ngày: "; cin.getline(q->info.ngay, 3);
		cout << "Tháng: "; cin.getline(q->info.thang, 3);
		cout << "Năm: "; cin.getline(q->info.nam, 5);
		break;
	}
	case 3: {
		cout << "\nSố lượng hiện tại: " << q->info.soluong << endl;
		cout << "Số lượng mới: ";
		cin >> q->info.soluong;
		break;
	}
	case 4: {
		cout << "\nLương hiện tại: " << q->info.luong << endl;
		cout << "Lương mới: ";
		cin >> q->info.luong;
		break;
	}
	case 5: {
		cout << "\n=== SỬA TẤT CẢ ===" << endl;
		strcpy_s(q->info.stt, stt);
		cout << "Tên CV: ";
		cin.sync();
		cin.getline(q->info.tenCV, 50);
		cout << "Ngày: "; cin.getline(q->info.ngay, 3);
		cout << "Tháng: "; cin.getline(q->info.thang, 3);
		cout << "Năm: "; cin.getline(q->info.nam, 3);
		cout << "Số lượng: "; cin >> q->info.soluong;
		cout << "Lương: "; cin >> q->info.luong;
		break;
	}
	}
	cout << "\nĐã sửa thành công!\n";
}
void Swap(TuyenDung& td1, TuyenDung& td2)
{
	TuyenDung x;
	x = td1;
	td1 = td2;
	td2 = x;
}
int TCTuyenDung(TuyenDung& td1, TuyenDung& td2, int tieuchi, int thutu) 
{
	int KQ = 0;
	switch (tieuchi) {
	case 1: KQ = strcmp(td1.stt, td2.stt); break;                   
	case 2: KQ = strcmp(td1.tenCV, td2.tenCV); break;                
	case 3: {                                                                      
		char hannop1[10], hannop2[10];
		strcpy_s(hannop1, td1.nam);
		strcat_s(hannop1, td1.thang);
		strcat_s(hannop1, td1.ngay);
		strcpy_s(hannop2, td2.nam);
		strcat_s(hannop2, td2.thang);
		strcat_s(hannop2, td2.ngay);
		KQ = strcmp(hannop1, hannop2);
		break;
	}
	case 4:
		if (td1.soluong > td2.soluong) KQ = 1;
		else if (td1.soluong < td2.soluong) KQ = -1;
		else KQ = 0;
		break;                                                                       
	case 5:
		if (td1.luong > td2.luong) KQ = 1;
		else if (td1.luong < td2.luong) KQ = -1;
		else KQ = 0;
		break;                                                                      
	}
	return KQ * thutu; 
}
void BubbleSort(Linklist& l, int tieuchi, int thutu) 
{
	pNode i, j;
	for (i = l.Head; i->next != nullptr; i = i->next)
		for (j = l.Head; j->next != nullptr; j = j->next)
			if (TCTuyenDung(j->info, j->next->info, tieuchi, thutu) > 0)
			{
				Swap(j->info, j->next->info);
			}		
}
void SelectionSort(Linklist& l, int tieuchi, int thutu) 
{
	if (IsEmpty(l) || l.Head->next == nullptr) return;
	pNode i, j, minNode;
	for (i = l.Head; i->next != nullptr; i = i->next) 
	{  
		minNode = i;
		for (j = i->next; j != nullptr; j = j->next) 
		{
			if (TCTuyenDung(minNode->info, j->info, tieuchi, thutu) > 0) 
			{
				minNode = j; 
			}
		}
		if (minNode != i) 
		{
			Swap(i->info, minNode->info);
		}
	}
}
void InterchangeSort(Linklist& l, int tieuchi, int thutu) 
{
	pNode i, j;
	for (i = l.Head; i != nullptr; i = i->next)      
		for (j = i->next; j != nullptr; j = j->next)
		{
			if (TCTuyenDung(i->info, j->info, tieuchi, thutu) > 0)
				Swap(i->info, j->info);
		}
}
void WriteFile(Linklist l, string filename)
{
	ofstream file(filename.c_str());
	if (!file)
	{
		cout << "\nKhông thể tạo file Output.txt!";
		return;
	}
	pNode p = l.Head;
	while (p != NULL)
	{
		file << p->info.stt << "," << p->info.tenCV << ",";
		file << p->info.ngay << "/" << p->info.thang << "/" << p->info.nam << ",";
		file << p->info.soluong << "," << p->info.luong << endl;
		p = p->next;
	}
	file.close();
	cout << "\nĐã ghi thành công danh sách ra file!";
}
int main()
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	Linklist list;
	Initial(list);
	TuyenDung ds[MAX];
	int sl = 0, stop;
	int chon;
	if (!ReadFile("TuyenDung.txt", ds, sl))
	{
		cout << "\nKhông đọc được file. Nhấn phím bất kì để thoát chương trình!";
		stop = _getch();
		return 0;
	}
	// chuyển dữ liệu từ mảng sang DSLK
	for (int i = 0; i < sl; i++)
	{
		AddtoTail(list, ds[i]);
	}
	do
	{
		system("cls");
		InMenu(mn_chinh, size(mn_chinh));
		cout << "\nMời bạn chọn: ";
		while (!(cin >> chon) || chon < 1 || chon > 8)
		{
			cout << "Vui lòng lựa chọn đúng tiêu chí (1 -> 8): ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		switch (chon)
		{
		case 1:
			system("cls");
			PrintList(list);
			cout << "\n\nNhấn phím bất kì để trở lại!";
			stop = _getch();
			break;
		case 2: {
			int tieuchi, phuongphap, thutu;
			do {
				system("cls");
				InMenu(mn_sapxep, size(mn_sapxep));
				cout << "Lựa chọn tiêu chí sắp xếp (1-5): ";
				cin >> tieuchi;
				if (tieuchi == 6) break;
				system("cls");
				InMenu(mn_lcsx, size(mn_lcsx));
				cout << "Lựa chọn phương pháp (1-3): ";
				cin >> phuongphap;
				if (phuongphap == 4) break;
				cout << "\n1.TĂNG DẦN" << endl;
				cout << "\n2.GIẢM DẦN" << endl;
				cout << "\nLựa chọn thứ tự: ";
				cin >> thutu;
				switch (thutu) 
				{
				case 1: thutu = 1; break;   
				case 2: thutu = -1; break; 
				default: thutu = 1; break;
				}
				system("cls");
				PrintList(list);
				cout << "\n=== DANH SÁCH TRƯỚC KHI SẮP XẾP ===\n\n";
				cout << "\nNhấn phím bất kỳ xem danh sách...";
				stop=_getch();
				switch (phuongphap) 
				{
				case 1: BubbleSort(list, tieuchi, thutu); break;
				case 2: SelectionSort(list, tieuchi, thutu); break;
				case 3: InterchangeSort(list, tieuchi, thutu); break;
				}
				system("cls");
				PrintList(list);
				cout << "\n=== DANH SÁCH SAU KHI SẮP XẾP ===\n\n";
				cout << "\nBạn có muốn tiếp tục (CHỌN 1)";
				cout << "\nBạn muốn trở lại sảnh chính (CHỌN BẤT KÌ)";
				cout << "\n Lựa chọn: ";
				cin >> phuongphap;
			} while (phuongphap == 1);
			cout << "\nNhấn phím bất kỳ để thoát...";
			stop=_getch();
			break;
		}
		case 3: {
			int chonTimKiem, tieptuc;
			do {
				system("cls");
				InMenu(mn_tk, size(mn_tk));
				cout << "Lựa chọn: ";
				while (!(cin >> chonTimKiem) || chonTimKiem < 1 || chonTimKiem > 6) {
					cout << "Chọn (1-6): "; cin.clear(); cin.ignore(1000, '\n');
				}
				cin.ignore(1000, '\n');
				if (chonTimKiem == 6) break;
				system("cls");
				PrintList(list);
				cout << "\nNhấn phím bất kỳ để tìm kiếm..."<<endl;
				stop=_getch();
				switch (chonTimKiem) {
				case 1: {
					char stt[4];
					cout << "\nNhập STT (VD: 001): ";
					do 
					{ 
						cin.getline(stt, 4);
					} while (strlen(stt) != 3);
					int soketqua = DemKetQuaSTT(list, stt);
					system("cls");
					if (soketqua > 0) {
						int cot = 0;
						gotoxy(cot, 3); cout << "STT"; gotoxy(cot + 8, 3); cout << "TÊN CÔNG VIỆC";
						gotoxy(cot + 33, 3); cout << "HẠN NỘP"; gotoxy(cot + 47, 3); cout << "SỐ LƯỢNG";
						gotoxy(cot + 64, 3); cout << "LƯƠNG";
						InTatCaKetQuaSTT(list, stt);
					}
					else {
						cout << "\nKhông tìm thấy STT: " << stt;
					}
					break;
				}
				case 2: {
					char tenCV[50];
					cout << "Nhập tên công việc: ";
					cin.getline(tenCV, 50);
					int soketqua = DemKetQuaTenCV(list, tenCV);
					system("cls");
					if (soketqua > 0) {
						int cot = 0;
						gotoxy(cot, 3); cout << "STT"; gotoxy(cot + 8, 3); cout << "TÊN CÔNG VIỆC";
						gotoxy(cot + 33, 3); cout << "HẠN NỘP"; gotoxy(cot + 47, 3); cout << "SỐ LƯỢNG";
						gotoxy(cot + 64, 3); cout << "LƯƠNG";
						InTatCaKetQuaTenCV(list, tenCV);
					}
					else {
						cout << "\nKhông tìm thấy: \"" << tenCV << "\"";
					}
					break;
				}
				case 3: {
					char hannop[9];
					cout << "Nhập hạn nộp (VD: 241215): ";
					cin >> hannop;
					int soketqua = DemKetQuaHanNop(list, hannop);
					system("cls");
					if (soketqua > 0) {
						int cot = 0;
						gotoxy(cot, 3); cout << "STT"; gotoxy(cot + 8, 3); cout << "TÊN CÔNG VIỆC";
						gotoxy(cot + 33, 3); cout << "HẠN NỘP"; gotoxy(cot + 47, 3); cout << "SỐ LƯỢNG";
						gotoxy(cot + 64, 3); cout << "LƯƠNG";
						InTatCaKetQuaHanNop(list, hannop);
					}
					else {
						cout << "\nKhông tìm thấy hạn nộp: " << hannop;
					}
					break;
				}
				case 4: {
					int soluong; 
					cout << "Nhập số lượng: "; 
					cin >> soluong;
					int soketqua = DemKetQuaSoLuong(list, soluong);
					system("cls");
					if (soketqua > 0) {
						int cot = 0;
						gotoxy(cot, 3); cout << "STT"; gotoxy(cot + 8, 3); cout << "TÊN CÔNG VIỆC";
						gotoxy(cot + 33, 3); cout << "HẠN NỘP"; gotoxy(cot + 47, 3); cout << "SỐ LƯỢNG";
						gotoxy(cot + 64, 3); cout << "LƯƠNG";
						InTatCaKetQuaSoLuong(list, soluong);
					}
					else {
						cout << "\nKhông tìm thấy số lượng: " << soluong;
					}
					break;
				}
				case 5: {
					float luong; 
					cout << "Nhập mức lương: "; 
					cin >> luong;
					int soketqua = DemKetQuaLuong(list, luong);
					system("cls");
					if (soketqua > 0) {
						int cot = 0;
						gotoxy(cot, 3); cout << "STT"; gotoxy(cot + 8, 3); cout << "TÊN CÔNG VIỆC";
						gotoxy(cot + 33, 3); cout << "HẠN NỘP"; gotoxy(cot + 47, 3); cout << "SỐ LƯỢNG";
						gotoxy(cot + 64, 3); cout << "LƯƠNG";
						InTatCaKetQuaLuong(list, luong);
					}
					else {
						cout << "\nKhông tìm thấy mức lương: "<< luong;
					}
					break;
				}
				}
				cout << "\n\n1. Tiếp tục tìm kiếm"<<endl;
				cout << "2. Quay lại sảnh chính" << endl;
				cout << "Lựa chọn của bạn: ";
				cin >> tieptuc; 
				cin.ignore();
			} while (tieptuc == 1);
			cout << "\nNhấn phím bất kỳ..."; 
			stop=_getch();
			break;
		}
		case 4:
		{
			int chonThem, tieptuc;
			do {
				system("cls");
				InMenu(mn_them, size(mn_them));
				cout << "\nMời chọn: ";
				while (!(cin >> chonThem) || chonThem < 1 || chonThem > 4)
				{
					cout << "Vui lòng chọn lại: ";
					cin.clear();
					cin.ignore(1000, '\n');
				}
				if (chonThem == 4) break;
				cin.ignore(1000, '\n');
				TuyenDung x;
				NhapCV(x);
				switch (chonThem)
				{
				case 1:
					AddtoHead(list, x);
					cout << "\nĐã thêm thành công vào đầu danh sách!" << endl;
					break;
				case 2:
					AddtoTail(list, x);
					cout << "\nĐã thêm thành công vào cuối danh sách!" << endl;
					break;
				case 3:
				{
					char stt[4];
					cout << "Nhập STT để chèn sau: ";
					cin.getline(stt, 4);
					AddafterQ(list, stt, x);
					break;
				}
				}
				system("cls");
				PrintList(list);
				cout << "\nDanh sách sau khi thêm!" << endl;
				cout << "\n1. Quay lại sảnh chờ" << endl;
				cout << "2. Tiếp tục thêm công việc mới" << endl;
				cout << "Lựa chọn: ";
				while (!(cin >> tieptuc) || tieptuc < 1 || tieptuc > 2)
				{
					cout << "Chọn: ";
					cin.clear();
					cin.ignore(1000, '\n');
				}
				cin.ignore(1000, '\n');
			} while (tieptuc == 2);
			cout << "\nNhấn phím bất kì để trở lại menu chính!" << endl;
			stop = _getch();
			break;
		}
		case 5: 
		{
			int chon;
			do {
				system("cls");
				InMenu(mn_xoa, size(mn_xoa));
				cout << "\nLựa chọn của bạn: ";
				while (!(cin >> chon) || chon < 1 || chon > 6) {
					cout << "\nVui lòng nhập số từ 1 đến 6!";
					cout << "\nLựa chọn: ";
					cin.clear();
					cin.ignore(1000, '\n');
				}
				cin.ignore(1000, '\n');
				switch (chon) {
				case 1: {
					system("cls");
					PrintList(list);
					DeleteFirst(list);
					break;
				}
				case 2: {
					system("cls");
					PrintList(list);
					DeleteEnd(list);
					break;
				}
				case 3: {
					char stt[4];
					system("cls");
					PrintList(list);
					cout << "\nDanh sách trước khi xóa theo STT\n\n";
					cout << "\nNhập STT cần xóa (VD: 001): ";

					do {
						cin.getline(stt, 4);
						if (strlen(stt) == 3) break;
						cout << "\nSTT phải đúng 3 ký tự (VD: 001)! ";
					} while (true);
					DeleteTheoSTT(list, stt);
					break;
				}
				case 4: {
					char stt[4];
					system("cls");
					PrintList(list);
					cout << "\nDanh sách trước khi xóa sau STT\n\n";
					cout << "\nNhập STT để xóa SAU (VD: 001): ";
					do {
						cin.getline(stt, 4);
						if (strlen(stt) == 3) break;
						cout << "\nSTT phải đúng 3 ký tự (VD: 001)! ";
					} while (true);
					DeleteAfterSTT(list, stt);
					break;
				}
				case 5: {
					system("cls");
					PrintList(list);
					cout << "\nBạn có chắc chắn muốn XÓA TOÀN BỘ danh sách?" << endl;
					cout << "1. Có, xóa toàn bộ" << endl;
					cout << "2. Không, hủy bỏ" << endl;
					cout << "Lựa chọn của bạn (1-2): ";
					int xacNhan;
					while (!(cin >> xacNhan) || (xacNhan < 1 || xacNhan > 2)) {
						cout << "Vui lòng chọn 1 hoặc 2: ";
						cin.clear();
						cin.ignore(1000, '\n');
					}
					if (xacNhan == 1) {
						DeleteALL(list);
						cout << "\nĐÃ XÓA TOÀN BỘ DANH SÁCH THÀNH CÔNG!" << endl;
					}
					else {
						cout << "\nĐã hủy xóa toàn bộ danh sách!" << endl;
					}
					break;
				}
				case 6: break;  
				}
				if (chon != 6) {
					system("cls");
					PrintList(list);
					cout << "\n\nDanh sách sau khi xóa thành công!\n\n";
					cout << "\nNhấn phím bất kỳ để tiếp tục...";
					stop = _getch();
				}
			} while (chon != 6);
			break;
		}
		case 6: 
		{
			int luachon;
			char stt[4];
			do {
				system("cls");
				InMenu(mn_sua, size(mn_sua));
				cout << "\nLựa chọn của bạn: ";
				cin >> luachon;
				cin.ignore();
				if (luachon == 6) break;
				system("cls");
				PrintList(list);
				cout << "\n=== NHẬP STT CẦN SỬA ===" << endl;
				cout << "STT là (VD: 001): ";
				cin.getline(stt, 4);
				SuaChiTiet(list, stt, luachon);
				system("cls");
				PrintList(list);
				cout << "\nĐÃ SỬA THÀNH CÔNG!" << endl;
				cout << "\n1. Tiếp tục sửa";
				cout << "\n2. Quay trở lại sảnh" << endl;
				cout << "Chọn: ";
				int tieptuc;
				cin >> tieptuc;
				cin.ignore();
				if (tieptuc == 2) luachon = 6;
			} while (luachon != 6);
			cout << "\nNhấn phím bất kỳ để quay trở lại...";
			stop = _getch();
			break;
		}
		case 7: 
		{
			system("cls");
			string file = "Output.txt";
			PrintList(list);
			WriteFile(list, file);
			cout << "\n\nNhấn phím bất kỳ để quay lại...";
			stop = _getch();
			break;
		}
		case 8:
			cout << "\nNhấn phím bất kì để thoát...";
			break;	
		}
	} while (chon != 8);
	stop = _getch();
	return 0;
}