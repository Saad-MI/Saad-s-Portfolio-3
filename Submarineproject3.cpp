

#include <iostream>
#include <string>
#include <vector>
#include <string>
#include <cctype>
#include <ctime>
#include <cstdlib>
#include <fstream>

using namespace std;

class Object {
private:
	int r;
	int c;
	string name;
	bool treasure;
	bool hidden = true;
	int Cashinvalue;
	bool cashedout = false;
	bool obtained = false;
public:
	Object(int ro, int co, string na, bool t, int v) {
		r = ro;
		c = co;
		name = na;
		treasure = t;
		Cashinvalue = v;
	}

	int getRow() {
		return r;
	}
	int getCol() {
		return c;
	}

	string getName() {
		return name;
	}

	bool isTreasure() {
		return treasure;
	}

	bool isHidden() {
		return hidden;
	}

	bool isObtained() {
		return obtained;
	}


	void reveal() {
		hidden = false;
	}

	void obtain() {
		obtained = true;
	}

	void hide() {
		hidden = true;
	}

	void cashout() {
		cashedout = true;
	}
	string getname() {
		return name;
	}

	int getvalue() {
		return Cashinvalue;
	}
};


class Door {
public:
	int row;
	int col;
	bool open = false;
	int index;
};

class Lever {
public:
	int row;
	int col;
	bool unlocked = false;
	int index;
};

class BreakableWall {
public:
	int row;
	int  col;
	int  durability;
	bool broken = false;
};

class Grid {
private:
	int rows;
	int cols;
	bool isSurface;
	vector<vector<char>> grid;
	vector<Object> objects;
	string Objectnames[6]{ "Aquaman's Trident: A mythical object said to be belonged to the king of the ocean", "Shrimp Fossil: It has been preserved for millions of years beneath the ocean", "Pirate Skull: The skull of a pirate who met his fate while searching for treasure", "Shipwreck : remains of a ship deep in the sea", "Compass: An old compass that points an unknown direction", "Old Treasure map: A torn map hinting to a long lost treasure" };
	vector<Door> doors;
	vector<Lever> levers;
	vector<BreakableWall> breaktheWall;

	//string ObjectInformaiton[6]{};


public:
	Grid(int r, int c, bool s) {
		rows = r;
		cols = c;
		grid = vector<vector<char>>(rows, vector<char>(cols, '.'));
		isSurface = s;
	}



	void printGrid(int Sr, int Sc, int range) {
		//Function below makes the full grid

		int camerasize = range * 2 + 1;

		int camleft = Sr - range;
		int camup = Sc - range;

		if (camleft < 0) {
			camleft = 0;
		}
		if (camup < 0) {
			camup = 0;
		}
		if (camleft > rows - camerasize) {
			camleft = rows - camerasize;
		}
		if (camup > cols - camerasize) {
			camup = cols - camerasize;
		}



		//Function below is used to print the grid
		for (int r = camleft; r < camleft + camerasize; r++) {

			for (int c = camup; c < camup + camerasize; c++) {

				for (int i = 0; i < objects.size(); i++) {

					if (objects[i].getRow() == r && objects[i].getCol() == c && !objects[i].isObtained() && grid[r][c] != '@') {
						if (objects[i].isTreasure()) {
							grid[r][c] = '$';
						}
						else {
							grid[r][c] = '!';
						}
					}


				}
				if (isSurface && r == 0 && grid[r][c] == '.') {
					grid[r][c] = '~';
				}
				cout << grid[r][c] << " ";

			}

			cout << "\n";
		}
	}
	/*
	void printGrid() {
		//Function below makes the full grid
		for (int i = 0; i < grid.size(); i++) {

			for (int j = 0; j < grid[i].size(); j++) {


				if (i == 0 && grid[i][j] == '.') {
					grid[i][j] = '~';
				}
				if (j == 0 || j == 11) {
					grid[i][j] = '#';
				}
				if (i == 10) {
					grid[i][j] = '#';

				}
			}
		}

		//Function below is used to print the grid
		for (int r = 0; r < rows; r++) {

			for (int c = 0; c < cols; c++) {

				for (int i = 0; i < objects.size(); i++) {

					if (objects[i].getRow() == r && objects[i].getCol() == c && !objects[i].isObtained()) {
						if (objects[i].isTreasure()) {
							grid[r][c] = '$';
						}
						else {
							grid[r][c] = '!';
						}
					}


				}

				cout << grid[r][c] << " ";

			}

			cout << "\n";
		}
	}
	*/

	void printborders() {
		for (int i = 0; i < grid.size(); i++) {

			for (int j = 0; j < grid[i].size(); j++) {


				if (i == 0) {
					if (isSurface) {
						grid[i][j] = '~';
					}
					else {
						grid[i][j] = '#';
					}
				}
				if (j == 0 || j == cols - 1) {
					grid[i][j] = '#';
				}
				if (i == rows - 1) {
					grid[i][j] = '#';

				}
			}
		}
	}


	void Gridsetter(int r, int c, char v) {
		grid[r][c] = v;
	}


	char Gridgetter(int r, int c) {
		return grid[r][c];
	}

	void RandomWalls(int number) {
		for (int i = 0; i < number; i++) {
			int num = rand() % 4 + 2;
			int x = rand() % 9 + 1;
			int y = rand() % 10 + 1;
			int direction = rand() % 4;

			for (int j = 0; j < num; j++) {
				if (direction == 0) {
					if (y > 10) {
						break;
					}
					grid[x][y] = '*';
					y++;
				}
				else if (direction == 1) {
					if (y < 1) {
						break;
					}
					grid[x][y] = '*';
					y--;
				}
				else if (direction == 2) {
					if (x < 2) {
						break;
					}
					grid[x][y] = '*';
					x--;
				}
				else if (direction == 3) {
					if (x > 9) {
						break;
					}
					grid[x][y] = '*';
					x++;
				}
			}

		}
	}

	void randomKelp() {
		for (int i = 0; i < 2; i++) {
			int column = rand() % 10 + 1;
			grid[8][column] = '}';
			grid[9][column] = '}';

		}

	}

	void RandomTreasures() {
		int treasures = rand() % 3 + 3;

		string Treasurenames[5] = { "Diamond gem", "Gold coin", "Ruby jewel", "Rare Pearl", "Emerald" };
		int Treasurevalues[5] = { 100, 25, 50, 15, 75 };

		while (treasures > 0) {
			int x = rand() % 8 + 1;
			int y = rand() % 10 + 1;

			if (grid[x][y] == '.') {
				int random = rand() % 5;
				//grid[x][y] = '$';

				treasures--;
				objects.push_back(Object(x, y, Treasurenames[random], true, Treasurevalues[random]));

			}


		}


	}

	void RandomObjects() {
		int objectstoplace = rand() % 3 + 3;

		while (objectstoplace > 0) {
			int x = rand() % 8 + 1;
			int y = rand() % 10 + 1;
			if (grid[x][y] == '.') {
				//grid[x][y] = '!';

				int randomobject = rand() % 6;
				objectstoplace--;
				objects.push_back(Object(x, y, Objectnames[randomobject], false, 0));

			}


		}

	}


	vector<Object> inspect(int Sr, int Sc, int strength) {
		vector<Object> Treasuref;
		for (int i = 0; i < objects.size(); i++) {
			if (abs(objects[i].getRow() - Sr) <= 1 && abs(objects[i].getCol() - Sc) <= 1) {
				if (objects[i].isTreasure()) {
					if (!objects[i].isObtained()) {
						objects[i].reveal();
						objects[i].obtain();
						cout << "You collected a " << objects[i].getname() << " that is worth " << objects[i].getvalue();
						cout << endl;
						Treasuref.push_back(objects[i]);

					}
				}

				else {
					objects[i].reveal();
					cout << "You came accross a " << objects[i].getName() << endl;
					cout << endl;

				}

			}
		}

		//lever code


		for (int i = 0; i < doors.size(); i++) {
			if (abs(doors[i].row - Sr) <= 1 && abs(doors[i].col - Sc) <= 1) {
				cout << "This door has index " << doors[i].index << endl;
			}
		}



		for (int i = 0; i < levers.size(); i++) {
			if (abs(levers[i].row - Sr) <= 1 && abs(levers[i].col - Sc) <= 1) {

				levers[i].unlocked = !levers[i].unlocked;
				if (levers[i].unlocked) {
					grid[levers[i].row][levers[i].col] = '/';
				}
				else {
					grid[levers[i].row][levers[i].col] = '\\';
				}

				for (int j = 0; j < doors.size(); j++) {
					if (doors[j].index == levers[i].index) {
						doors[j].open = levers[i].unlocked;
						if (doors[j].open) {
							grid[doors[j].row][doors[j].col] = '.';
						}
						else {
							grid[doors[j].row][doors[j].col] = '|';
						}
					}
				}

				if (levers[i].unlocked) {
					cout << "Lever " << levers[i].index << " used and the matching door(s) has opened" << endl;
				}
				else {
					cout << "Lever " << levers[i].index << " used! and the matching door(s) has been closed" << endl;;
				}

				/*		if (doors[i].open == false) {
							doors[i].open = true;
							grid[doors[i].row][doors[i].col] = '.';
							grid[levers[i].row][levers[i].col] = '/';
							cout << "Lever " << levers[i].index << " has been used and the corresponding door has been opened!" << endl;
						}
						else {
							doors[i].open = false;
							grid[doors[i].row][doors[i].col] = '|';
							grid[levers[i].row][levers[i].col] = '\\';
							cout << "Lever " << levers[i].index << " has been used and the corresponding door has been closed!" << endl;

						}*/


			}
		}

		//will add breakable wall loop inder here

		for (int i = 0; i < breaktheWall.size(); i++) {
			if (!breaktheWall[i].broken &&  abs(breaktheWall[i].row - Sr) <= 1 && abs(breaktheWall[i].col - Sc  ) <= 1) {
				cout << "This wall has a durability of " << breaktheWall[i].durability << endl;
				//ability to break walls only if have enough strength

				if (strength >= breaktheWall[i].durability) {
					breaktheWall[i].broken = true;


					grid[breaktheWall[i].row][breaktheWall[i].col] = '.';
					cout << "You have broken through this wall!" << endl;
				}
				else {
					cout << "Your strength of " << strength << " Is too low to break this wall!" << endl;

				}
			}
		}




		return Treasuref;
	}

	void collect() {
		for (int i = 0; i < objects.size(); i++) {

			if (objects[i].isTreasure() && objects[i].isObtained()) {
				if (grid[objects[i].getRow()][objects[i].getCol()] != '@') {
					grid[objects[i].getRow()][objects[i].getCol()] = '.';
					objects[i].hide();
					cout << endl;
				}


			}
		}
	}

	bool isWall(int r, int c) {
		char w = grid[r][c];
		if (w == '#') {
			return true;
		}
		else if (w == '*') {
			return true;
		}
		else if (w == '}') {
			return true;
		}
		else if (w == '|') {
			return true;
		}
		else if (w == '\\') {
			return true;
		}
		else if (w == '/') {
			return true;
		}
		else if (w == 'X') {
			return true;
		}
		return false;
	}


	string NameofWal(int r, int c) {
		if (grid[r][c] == '*') {
			return "Coral reef";
		}
		else if (grid[r][c] == '#') {
			return "Wall";
		}
		else if (grid[r][c] == '}') {
			return "Kelp";
		}
		else if (grid[r][c] == '|') {
			return "Door";
		}
		else if (grid[r][c] == '\\' || grid[r][c] == '/') {
			return "Lever";
		}
		else if (grid[r][c] == 'X') {
			return "Breakable wall";
		}
		return "Wall";
	}

	void addDoor(int row, int col, int index) {
		Door DoorOne;

		DoorOne.row = row;
		DoorOne.col = col;
		DoorOne.index = index;
		DoorOne.index = index;

		doors.push_back(DoorOne);
		grid[row][col] = '|';
	}

	void addLever(int row, int col, int index) {
		Lever LeverOne;

		LeverOne.row = row;
		LeverOne.col = col;
		LeverOne.index = index;
		LeverOne.index = index;

		levers.push_back(LeverOne);
		grid[row][col] = '\\';
	}

	void addBreakableWall(int row, int col, int durability) {
		BreakableWall wall;

		wall.row = row;
		wall.col = col;

		wall.durability = durability;

		breaktheWall.push_back(wall);


		grid[row][col] = 'X';
	}





	void addRuins() {


		grid[6][2] = '.';
		grid[6][3] = '.';
		grid[6][4] = '.';

		grid[8][1] = '.';
		grid[8][2] = '.';
		grid[8][5] = '.';
		grid[8][6] = '.';


		grid[9][1] = '.';
		grid[9][2] = '.';



		grid[8][3] = '#';
		grid[7][3] = '#';

		grid[9][3] = '#';
		grid[7][1] = '#';
		grid[5][1] = '.';
		grid[5][2] = '.';

		addDoor(7, 2, 1);
		addLever(4, 1, 1);
		objects.push_back(Object(9, 1, "Transparent diamond", true, 400));

		grid[7][10] = '#';
		grid[8][8] = '#';
		grid[7][9] = '#';

		grid[8][9] = '.';
		grid[8][10] = '.';

		grid[9][9] = '.';

		grid[9][10] = '.';

		grid[9][7] = '.';

		addDoor(9, 8, 1);
		objects.push_back(Object(9, 10, "Rolex", true, 225));

	}


	void addPit() {
		grid[7][4] = '.';
		grid[9][4] = '.';

		grid[8][3] = '#';

		grid[8][5] = '#';


		grid[9][3] = '#';

		grid[9][5] = '#';
		addBreakableWall(8, 4, 3);
		objects.push_back(Object(9, 4, "GTA 6 Disk", true, 225));

	}
	//writes  what th t map looks like included with doors, levers, breakable
	void save(ofstream& out) {
		for (int r = 0; r < rows; r++) {

			for (int c = 0; c < cols;c++) {
				out << grid[r][c];

			}
			out << endl;
		}


		out << objects.size() << endl;
		for (int i = 0; i < objects.size(); i++) {

			out << objects[i].getRow() << " " << objects[i].getCol() <<  " " << objects[i].isTreasure() << "  " << objects[i].getvalue() << " " << objects[i].isObtained() << endl;
			out << objects[i].getName() << endl;


		}
		out << doors.size() << endl;
		for (int i = 0; i < doors.size(); i++) {

			out <<  doors[i].row << " "   << doors[i].col << " " << doors[i].index << "  " << doors[i].open << endl;
		}


		out << levers.size() << endl;
		for (int i = 0; i < levers.size(); i++) {

			out <<  levers[i].row << "  " << levers[i].col << "  " <<  levers[i].index << " " << levers[i].unlocked << endl;
		}

		out << breaktheWall.size() << endl;
		for (int i = 0; i < breaktheWall.size(); i++) {
			out << breaktheWall[i].row  << "  " << breaktheWall[i].col << " " << breaktheWall[i].durability << "  " <<  breaktheWall[i].broken << endl;

		}
	}

	void load(ifstream& in) {

		for (int r = 0;r < rows; r++) {
			string currentRow;
			in >> currentRow;
			for (int c = 0; c < cols; c++) {
				grid[r][c] = currentRow[c];
			}
		}


		int count;

		objects.clear();
		in >> count;

		for (int i = 0; i < count;i++) {
			int r;
			int c;
			int value;
			bool treasure;
			bool obtained;
			string name;

			in >> r >> c >> treasure >> value >> obtained;

			string leftover;
			getline(in, leftover);
			getline(in, name);

			Object obj(r, c, name, treasure, value);
			if (obtained) {

				obj.obtain();

			}
			objects.push_back(obj);
		}

		doors.clear();
		in >> count;
		for (int i = 0; i < count; i++) {

			Door d;
			in >> d.row >> d.col >> d.index >> d.open;
			doors.push_back(d);
		}

		levers.clear();
		in >>  count;
		for (int i = 0; i < count; i++ ) {
			Lever l;
			in >> l.row >> l.col >> l.index >> l.unlocked;

			levers.push_back(l);
		}



		breaktheWall.clear();
		in >> count;
		for (int i = 0; i < count; i++) {
			BreakableWall w;
			in >> w.row >> w.col >> w.durability >> w.broken;
			breaktheWall.push_back(w);
		}
	}




};







class Submarine {
private:
	int r;
	int c;
	int oxygen;
	vector<Object> treasuresfound;
	int totalcash;
	int strength;
	int cameraRange;
	int oxygenCapacity;


public:
	Submarine(int row, int col, int o) {
		r = row;
		c = col;
		oxygen = o;
		strength = 1;
		oxygenCapacity = o;
		cameraRange = 2;
		totalcash = 0;
	}

	int getStrength() {
		return strength;
	}

	//position of submarine on the board
	//Oxygen tank 
	//treasures stored

	int getRow() const {
		return r;
	}
	int getCol() const {
		return c;
	}

	void setSubposition(int row, int col) {
		r = row;
		c = col;
	}

	void down() {
		r++;
	}

	void up() {
		r--;
	}

	void left() {
		c--;
	}

	void right() {
		c++;
	}

	void looseoxygen() {
		oxygen -= 5;
	}

	bool outofoxygen() {
		if (oxygen <= 0) {
			return true;
		}
		return false;
	}
	void addTreasure(Object t) {
		treasuresfound.push_back(t);
	}

	vector<Object> Treasuresgotten() {
		return treasuresfound;
	}

	void Emptybag() {

		vector<Object> New;
		treasuresfound = New;

	}

	int getOxygen() {
		return oxygen;
	}

	void resetOxygen() {
		oxygen = oxygenCapacity;
	}

	int getOxygenCapacity() {
		return oxygenCapacity;
	}

	void upgradeOxygen() {

		oxygenCapacity += 20;

		oxygen = oxygenCapacity;
	}
	int getCameraRange() {
		return cameraRange;
	}

	int getMoney() {
		return totalcash;

	}

	void addMoney(int amount) {
		totalcash += amount;
	}

	bool enoughcash(int cost) {
		if (totalcash < cost) {
			return false;
		}
		totalcash -= cost;
		return true;
	}


	void upgradeStrength() {
		strength++;
	}

	void upgradeCamera() {
		cameraRange++;
	}

	void save(ofstream& out) {
		out << r << " "  << c << " " << oxygen << " " << oxygenCapacity << " " << strength << "  " << cameraRange << " " <<  totalcash << endl;
	}

	void load(ifstream& in) {
		in >> r >> c >> oxygen >> oxygenCapacity >> strength >> cameraRange >> totalcash;
	}
};


void shop(Submarine& S) {
	while (true) {
		cout << endl;
		cout << "--------- Upgrade Shop --------" << endl;
		cout << "Cash: $" << S.getMoney() << endl;

		cout << "1) Purchase a bigger Oxygen tank(+20) - $50" << endl;
		cout << "2) Increase camera range - $75" << endl;

		cout << "3) Train(+1 strength) - $60" << endl;
		cout << "4) Leave shop" << endl;

		string choice;
		getline(cin, choice);
		if (choice == "1") {
			if (S.enoughcash(50)) {
				S.upgradeOxygen();
				cout << "Your Oxygen capacity increased to " << S.getOxygenCapacity() << "!" << endl;
			}

			else {

				cout << "You have Insufficient balance!" << endl;
			}
		}
		else if (choice == "2") {
			if (S.getCameraRange() >= 4) {

				cout << "Camera is already maxed out!" << endl;
			}
			else if (S.enoughcash(75)) {

				S.upgradeCamera();
				cout << "Your camera range has been upgraded!" << endl;
			}
			else {

				cout << "You have Insufficient balance!" << endl;
			}
		}
		else if (choice == "3") {
			if (S.enoughcash(60)) {

				S.upgradeStrength();
				cout << "Strength is now " << S.getStrength() <<  "!" << endl;
			}
			else {
				cout <<  "You have Insufficient balance!" << endl;
			}
		}
		else if (choice == "4" ) {
			cout << "You Left the shop." << endl << endl;

			return;
		}
		else {
			cout  << "Enter a number from 1 to 4." << endl;
		}

	}
}

void saveGame(vector<Grid>& areas, Submarine& S, int currentgrid) {
	ofstream out("savegamedata.txt");


	out << currentgrid << endl;
	S.save(out);
	areas[0].save(out);
	areas[1].save(out);

	cout << "Your game has been saved!" << endl;

}

bool loadGame(vector<Grid>& areas, Submarine& S, int& currentgrid) {
	ifstream in("savegamedata.txt");

	if (!in) {
		return false;
	}

	in >> currentgrid;
	S.load(in);

	areas.clear();
	areas.push_back(Grid(11, 12, true));    
	areas.push_back(Grid(11, 12, false));
	areas[0].load(in);
	areas[1].load(in);

	return true;
}


void playGame(vector<Grid>& areas, Submarine& S, int currentgrid);

void game() {

	//vector<vector<char>> Grid(11, vector<char>(12, '.'));
	vector<Grid> areas;
	areas.push_back(Grid(11, 12, true));
	int currentgrid = 0;
	areas[currentgrid].printborders();

	areas[currentgrid].RandomWalls(3);
	areas[currentgrid].randomKelp();

	areas[currentgrid].addDoor(10, 9, 2);

	areas[currentgrid].addLever(5, 1, 2);
	areas[currentgrid].Gridsetter(4, 1, '.');
	areas[currentgrid].Gridsetter(5, 2, '.');
	areas[currentgrid].Gridsetter(6, 1, '.');



	areas[currentgrid].Gridsetter(9, 9, '.');
	areas[currentgrid].Gridsetter(5, 5, 'O');
	areas[currentgrid].Gridsetter(8, 9, 'O');
	areas[currentgrid].Gridsetter(4, 2, 'O');

	areas[currentgrid].addPit();

	areas[currentgrid].RandomTreasures();
	areas[currentgrid].RandomObjects();
	areas.push_back(Grid(11, 12, false));
	int areaTwo = 1;
	areas[1].printborders();
	areas[1].RandomWalls(1);
	areas[1].addRuins();

	//areas[1].randomKelp();

	areas[1].Gridsetter(0, 9, '.');
	areas[1].Gridsetter(1, 9, '.');
	areas[1].Gridsetter(2, 9, 'O');

	areas[1].Gridsetter(6, 5, 'O');
	areas[1].Gridsetter(6, 6, 'O');
	areas[1].Gridsetter(7, 5, 'O');
	areas[1].Gridsetter(7, 6, 'O');

	areas[1].RandomTreasures();
	areas[1].RandomObjects();

	Submarine S(0, 5, 100);
	areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
	playGame(areas, S, currentgrid);
}

void playGame(vector<Grid>& areas, Submarine& S, int currentgrid) {
	areas[currentgrid].printGrid(S.getRow(), S.getCol(), S.getCameraRange());	//vec(Objects) total
	vector<Object> Totaltreasures;
	cout << "Oxygen: " << S.getOxygen() << "/" << S.getOxygenCapacity() << endl;


	bool onBubble = false;
	while (!S.outofoxygen()) {
		cout << "Type; W,A,S,D to move or i to inspect: " << endl;


		string input;
		getline(cin, input);
		cout << "======================================================" << endl;

		if (input.length() != 1) {
			cout << "Enter only one letter" << endl;
			continue;
		}
		//cin >> input;
		cout << endl;

		input = tolower(input[0]);
		if (input != "i" && input != "w" && input != "s" && input != "a" && input != "d" && input != "u" && input != "l") {
			cout << "Invalid character was entered, Please enter a valid character " << endl;

		}


		if (input == "s" && currentgrid == 0 && S.getRow() == 10) {
			areas[currentgrid].collect();
			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');

			currentgrid = 1;
			S.setSubposition(0, S.getCol());
			onBubble = false;
			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();

		}
		else if (input == "w" && currentgrid == 1 && S.getRow() == 0) {
			areas[currentgrid].collect();
			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');

			currentgrid = 0;
			S.setSubposition(10, S.getCol());
			onBubble = false;
			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();
		}
		else if (input == "i") {

			vector<Object> foundtreasures = areas[currentgrid].inspect(S.getRow(), S.getCol(), S.getStrength());

			for (Object treasure : foundtreasures) {
				S.addTreasure(treasure);
			}

			areas[currentgrid].collect();





		}
		else if (input == "u") {
			if (currentgrid == 0 && S.getRow() == 0) {
				shop(S);
			}
			else {
				cout << "You are only allowed to upgrade at the surface!" << endl;
			}
			

		}
		else if (input == "l") {
			if (currentgrid == 0 && S.getRow() == 0) {
				saveGame(areas, S, currentgrid);
			}
			else {
				cout << "You are only allowed to save at the surface!" << endl;
			}
		}
		else if (input == "s" && (!areas[currentgrid].isWall(S.getRow() + 1, S.getCol()))) {
			areas[currentgrid].collect();

			if (onBubble) {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), 'O');
			}
			else {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');
			}


			S.down();
			//
			onBubble = (areas[currentgrid].Gridgetter(S.getRow(), S.getCol()) == 'O');

			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();

		}






		else if (input == "d" && (!areas[currentgrid].isWall(S.getRow(), S.getCol() + 1))) {
			areas[currentgrid].collect();

			if (onBubble) {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), 'O');
			}
			else {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');
			}

			S.right();
			onBubble = (areas[currentgrid].Gridgetter(S.getRow(), S.getCol()) == 'O');

			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();






		}
		else if (input == "w" && S.getRow() > 0 && (!areas[currentgrid].isWall(S.getRow() - 1, S.getCol()))) {
			areas[currentgrid].collect();

			if (onBubble) {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), 'O');
			}
			else {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');
			}


			S.up();
			onBubble = (areas[currentgrid].Gridgetter(S.getRow(), S.getCol()) == 'O');

			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();

		}
		else if (input == "a" && (!areas[currentgrid].isWall(S.getRow(), S.getCol() - 1))) {
			areas[currentgrid].collect();

			if (onBubble) {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), 'O');
			}
			else {
				areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '.');
			}


			S.left();
			onBubble = (areas[currentgrid].Gridgetter(S.getRow(), S.getCol()) == 'O');

			areas[currentgrid].Gridsetter(S.getRow(), S.getCol(), '@');
			S.looseoxygen();

		}
		else if (input == "w" && S.getRow() == 0) {

			cout << "Oops, you are at the surfaces. Try again:" << endl;
		}
		else {
			if (input == "s") {
				cout << "Oops, you hit a " << areas[currentgrid].NameofWal(S.getRow() + 1, S.getCol()) << "! Pick a different direction" << endl;
			}
			else if (input == "w") {
				cout << "Oops, you hit a " << areas[currentgrid].NameofWal(S.getRow() - 1, S.getCol()) << "! Pick a different direction" << endl;
			}if (input == "d") {
				cout << "Oops, you hit a " << areas[currentgrid].NameofWal(S.getRow(), S.getCol() + 1) << "! Pick a different direction" << endl;
			}if (input == "a") {
				cout << "Oops, you hit a " << areas[currentgrid].NameofWal(S.getRow(), S.getCol() - 1) << "! Pick a different direction" << endl;
			}
		}
		if (onBubble) {
			S.resetOxygen();
		}
		if (currentgrid == 0 && S.getRow() == 0 && S.Treasuresgotten().size() > 0) {
			vector<Object> Currenttreasures = S.Treasuresgotten();
			S.Emptybag();
			cout << "Total Treasures collected:\n";
			//cout << endl;
			int DescentEarnings = 0;
			for (int i = 0; i < Currenttreasures.size(); i++) {

				Totaltreasures.push_back(Currenttreasures[i]);
				//cout << Totaltreasures[i].getname() << " which is worth $" << Totaltreasures[i].getvalue() << "\n";
				DescentEarnings += Currenttreasures[i].getvalue();


			}
			S.addMoney(DescentEarnings);
			for (int i = 0; i < Totaltreasures.size(); i++) {
				cout << "    . A " << Totaltreasures[i].getname() << " which is worth $" << Totaltreasures[i].getvalue() << "\n";

			}
			cout << endl;
			cout << "Earnings this descent: $" << DescentEarnings << endl;

			cout << endl;
			cout << "Total Earnings: $" << S.getMoney() << endl;
			cout << endl;

		}

		areas[currentgrid].printGrid(S.getRow(), S.getCol(), S.getCameraRange());
		cout << endl;
		if (S.getRow() == 0 && currentgrid == 0) {
			S.resetOxygen();
			cout << "Your oxygen tank is full!" << endl;
			cout << "Total Cash: $" << S.getMoney() << endl;
			cout << "Strength:  " << S.getStrength() << endl;
			cout << "Oxygen Capacity: " << S.getOxygenCapacity() << endl;
			cout << "Camera Range: " << S.getCameraRange() << endl;
			cout << "Enter U to open Upgradable shop" << endl;
			cout << "Press L to Save your game" << endl;
		}
		cout << "Oxygen: " << S.getOxygen() << "/" << S.getOxygenCapacity() << endl;

	}

	cout << "Your oxygen tank is empty, you Lost!" << endl;
	cout << endl;
}

void ContinueGame() {
	vector<Grid> areas;
	Submarine S(0, 5, 100);
	int currentgrid = 0;

	if (loadGame(areas, S, currentgrid)) {
		cout << "Your Save game has been loaded!" << endl;
		playGame(areas, S, currentgrid);
	}
	else {
		cout << "No save  file found" << endl;
		cout << endl;
	}
}





int main() {
	srand(time(0));
	bool playing = true;

	while (playing) {
		cout << "Main Menu:" << endl;
		cout << endl;
		cout << "1) Start a New Game" << endl;
		cout << "2) Load Saved Game" << endl;
		cout << "3) Exit Game" << endl;




		string input;
		getline(cin, input);

		if (input == "1") {
			game();

		}
		else if (input == "2") {
			ContinueGame();
		}
		else if (input == "3") {
			return 0;
		}
		else {
			cout << "Enter either 1,2  or 3" << endl;

		}
	}




	//Submarine S(0, 4, 20);
	//gameboard.printGrid(S.getRow(), S.getCol()); Just working on initiating the submarine on the map right now






}






//quest





