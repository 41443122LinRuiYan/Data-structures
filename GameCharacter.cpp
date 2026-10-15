#include <cstdlib>
#include <cstring>
#include <iostream>
using namespace std;


class GameCharacter
{
private:
	string name;
	int hp;
	int save_hp=100;
	int level;
public:
	GameCharacter() : name(""), hp(0), save_hp(0), level(1) {}
	GameCharacter(string n, int h ,int l):name(n),hp(h),level(l) {
	}
	void damage(int value) {
		hp -= value;
		if (hp <= 0) {
			hp = 0;
		}
	}
	void heal(int value) {
		hp += value;
		if (hp >= 100) {
			hp = save_hp;
		}
	}
	void levelUp() {
		level += 1;
		hp = 0;
		hp = save_hp;
	}
	void show() {
		cout << endl;
		cout << "名稱:" << this->name << endl;
		cout << "血量:" << this->hp << endl;
		cout << "等級:" << this->level << endl;
		cout << endl;
	}
	~GameCharacter() {};
};

int main(void) {
	int n = 0;
	
	cout << "請輸入角色人數:";
	cin >> n;
	GameCharacter* array = new GameCharacter[n];
	for (int i = 0; i < n; i++) {
		string name;
		int hp, level;
		cout << "===== 角色 " << i+1 << " ===== " << endl;
		cout << "名稱: ";
		cin >> name;
		cout << "血量: ";
		cin >> hp;
		if (hp > 100) {
			cout << "血量不可超過100" << endl;;
			cout << "血量自動設置為100"<<endl;
			hp = 100;
		}
		cout << "等級: ";
		cin >> level;
		array[i]= GameCharacter(name, hp, level);
	}
	cout << "===== 選單 =====" << endl;
	cout << "1. 扣血" << endl;
	cout << "2. 回血" << endl;
	cout << "3. 升級" << endl;
	cout << "4. show角色資料" << endl;
	cout << "5. show角色全部資料" << endl;
	cout << "0. 結束" << endl;
	int x;
	int y;
	while (1) {
		cout << "請選擇角色:";
		cin >> x;
		x--;
		cout << "選擇功能:";
		cin >> y;
		if (y == 0) break;
		switch (y) {
			case 1:
				int v;
				cout << "扣除血量:";
				cin >> v;
				array[x].damage(v);
				array[x].show();
				break;
			case 2:
				int v1;
				cout << "回復血量:";
				cin >> v1;
				array[x].heal(v1);
				array[x].show();
				break;
			case 3:
				array[x].levelUp();
				array[x].show();
				break;
			case 4:
				array[x].show();
				break;
			case 5:
				for (int i = 0; i < n; i++) {
					array[i].show();
				}
				break;
		}
	}
	delete[] array;
}