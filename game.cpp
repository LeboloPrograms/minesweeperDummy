#include <iomanip>
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <SFML/Graphics.hpp>
using namespace std;
class tile {
private:
	int width;
	int length;
	int height;
	int tall;

	bool boom;
	bool flag;
	bool visab;

	int howManBoTou;

public:
	tile(int wid, int hei) {
		width = wid;
		height = hei;
		length = 32;
		tall = 32;
		boom = false;
		flag = false;
		visab = false;
		howManBoTou = 0;
	}

	int getHeight() {
		return height;
	}
	int getWidth() {
		return width;
	}
	bool getBoom() {
		return boom;
	}
	bool getFlag() {
		return flag;
	}
	bool getVis() {
		return visab;
	}
	int getLen() {
		return length;
	}
	int getTall() {
		return tall;
	}
	int getHowManBomie() {
		return howManBoTou;
	}
	void setBoom(bool hi) {
		boom = hi;
	}
	void setFlag(bool fla) {
		flag = fla;
	}
	void setVis(bool vis) {
		visab = vis;
	}
	void setLen(int i) {
		length = length*i;
	}
	void setTall(int i) {
		tall = tall*i;
	}
	void setHowManBo(int i) {
		howManBoTou = i;
	}

};

class game {
private:
	int width;
	int height;
	int bombs;
	vector<tile> wherBo;
	int flagCounti;
	int realTiles;
public:
	game() {

	}
	game(int wid, int hei, int bo) {
		width = wid;
		height = hei;
		bombs = bo;
		flagCounti = 0;
		realTiles = 0;
		putBombs();
	}
	void addCounti() {
		flagCounti++;
	}
	void minCounti() {
		flagCounti--;
	}
	void addReal() {
		realTiles++;
	}
	void minReal() {
		realTiles--;
	}
	int getCounti() {
		return flagCounti;
	}

	mt19937 random_mt;
	int Random(int min, int max)
	{
		uniform_int_distribution<int> dist(min, max);
		return dist(random_mt);
	}
	vector<int> adjTileFinder(int i) {
		vector<int> adj;

		adj.push_back(exactXYFinder(wherBo.at(i).getLen() - 32, wherBo.at(i).getTall() - 32));
		adj.push_back(exactXYFinder(wherBo.at(i).getLen(), wherBo.at(i).getTall() - 32));
		adj.push_back(exactXYFinder(wherBo.at(i).getLen() + 32, wherBo.at(i).getTall() - 32));


		adj.push_back(exactXYFinder(wherBo.at(i).getLen() - 32, wherBo.at(i).getTall()));
		adj.push_back(exactXYFinder(wherBo.at(i).getLen() + 32, wherBo.at(i).getTall()));

		adj.push_back(exactXYFinder(wherBo.at(i).getLen() - 32, wherBo.at(i).getTall() + 32));
		adj.push_back(exactXYFinder(wherBo.at(i).getLen(), wherBo.at(i).getTall() + 32));
		adj.push_back(exactXYFinder(wherBo.at(i).getLen() + 32, wherBo.at(i).getTall() + 32));

		
		return adj;
	}
	vector<tile> goBackBomb() {
		return wherBo;
	}
	void updateWherBo(vector<tile> newBo) {
		wherBo = newBo;
	}

	int howManReal() {
		return realTiles;
	}
	int howManBombAre() {
		return bombs;
	}
	void putBombs() {
		int added = 0;
		for (int k = 0; k < height; k++) {
			for (int h = 0; h < width; h++) {
				wherBo.push_back(tile(h, k));
				wherBo.back().setLen(h + 1);
				wherBo.back().setTall(k + 1);
			}
		}

		while (added != bombs) {
			int raW = Random(0, width);
			int raH = Random(0, height);
			for (int u = 0; u < wherBo.size(); u++) {
				if (raW == wherBo.at(u).getWidth() && raH == wherBo.at(u).getHeight()) {
					if (wherBo.at(u).getBoom() == false) {
						wherBo.at(u).setBoom(true);
						added++;
					}
				}
			}
		}
	}
	void reLoadBombs() {
		int added = 0;
		for (int k = 0; k < wherBo.size(); k++) {
			wherBo.at(k).setBoom(false);
			wherBo.at(k).setFlag(false);
			wherBo.at(k).setHowManBo(0);
			wherBo.at(k).setVis(false);
		}
		while (added != bombs) {
			int raW = Random(0, width);
			int raH = Random(0, height);
			for (int u = 0; u < wherBo.size(); u++) {
				if (raW == wherBo.at(u).getWidth() && raH == wherBo.at(u).getHeight()) {
					if (wherBo.at(u).getBoom() == false) {
						wherBo.at(u).setBoom(true);
						added++;
					}
				}
			}
		}
	}
	int exactXYFinder(int x, int y) {
		int thePlace = -1;
		for (int i = 0; i < wherBo.size(); i++) {
			if (wherBo.at(i).getLen() == x && wherBo.at(i).getTall() == y) {
				thePlace = i;
			}
		}
		return thePlace;
	}
	int findXY(int x, int y) {
		int thePlace = -1;
		for (int i = 0; i < wherBo.size(); i++) {
			if (wherBo.at(i).getLen() >= x && x >= wherBo.at(i).getLen() - 32) {
				if (wherBo.at(i).getTall() >= y && y >= wherBo.at(i).getTall() - 32) {
					thePlace = i;
				}
			}
		}
		return thePlace;
	}
	void reloadBoard(int bo) {
		bombs = bo;
		flagCounti = 0;
		realTiles = 0;
		reLoadBombs();
	}
	void numBoardBomb(map<int, vector<int>> typhoon) {
		bombs = 0;
		flagCounti = 0;
		realTiles = 0;
		for (int k = 0; k < wherBo.size(); k++) {
			wherBo.at(k).setBoom(false);
			wherBo.at(k).setFlag(false);
			wherBo.at(k).setHowManBo(0);
			wherBo.at(k).setVis(false);
		}
		int k = 0;
		for (int i = 0; i < typhoon.size(); i++) {
			for (int x = 0; x < typhoon.at(i).size(); x++) {
				if (typhoon.at(i).at(x) == 1) {
					wherBo.at(k).setBoom(true);
					bombs++;
				}
				k++;
			}
		}
	}
	void exposeThem(int i) {
		vector<int> adjTiles;
		adjTiles = adjTileFinder(i);
		bool aBomb = false;
		int p = 0;
		if (wherBo.at(i).getVis() == false) {
			wherBo.at(i).setVis(true);
			realTiles++;
		}
		for (int x = 0; x < adjTiles.size(); x++) {
			if (adjTiles.at(x) != -1) {
				if (wherBo.at(adjTiles.at(x)).getBoom() == true) {
					aBomb = true;
					p++;
				}
			}
		}
		wherBo.at(i).setHowManBo(p);

		if (aBomb == false) {
			for (int x = 0; x < adjTiles.size(); x++) {
				if (adjTiles.at(x) != -1) {
					if (wherBo.at(adjTiles.at(x)).getVis() == false) {
						wherBo.at(adjTiles.at(x)).setVis(true);
						realTiles++;
						if (wherBo.at(adjTiles.at(x)).getFlag() == true) {
							wherBo.at(adjTiles.at(x)).setFlag(false);
							minCounti();
						}
						for (int x = 0; x < adjTiles.size(); x++) {
							if (adjTiles.at(x) != -1) {
								exposeThem(adjTiles.at(x));
							}
						}
					}
				}
			}
		}
	}
	
};
