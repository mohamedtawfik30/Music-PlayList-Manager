#include <iostream>
#include <random>
#include <fstream>
#include <string>

 using namespace std; 

class Node { 
public:
	string song;
	  Node* next;
	  Node* prev; 
	  bool favourite = false;
};

const int row = 2; 
const int col = 4;
int currentsong = 1;

int CountSongs(Node*);

string PlayList = "PlayList.txt";
string FavoutiteList = "FavList.txt";

Node* fav = NULL;


string arr[row][col] = { {"nasenyleh","arrabhabibi","heyadi","b7bk"},{"yaanayala","sebtfra8kbeer","aywagai","odammraytha"} };

void MainMenuScreen(Node*&);
void AddSong(Node*&, string);

int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}
Node* CreateNode(string music)
{
	Node* newnode = new Node(); 
	newnode->song = music;
	return newnode; 
}

void SavePlayListToFile(Node* node,string FileName)
{
	fstream MyFile; MyFile.open(FileName, ios::out);
	if (MyFile.is_open())
	{
		while (node != NULL)
		{
			MyFile << node->song << endl;
			node = node->next;
		}
	}
	MyFile.close();
}
void LoadPlayListFromFile(Node*& node,string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			AddSong(node, Line);
		}
	}
	MyFile.close();
}
void DeleteSong(Node*& head, string music) 
{
	if (head == NULL)
		return;

	Node* current = head;

	while (current != NULL && current->song != music) 
		current = current->next;

	if (current == NULL) return;

	if (current->prev != NULL)
		current->prev->next = current->next;
	else 
		head = current->next;

	if (current->next != NULL)
		current->next->prev = current->prev;
	
	delete current;

	int total = CountSongs(head);

	if (currentsong > total)
		currentsong = total;

	if (currentsong < 1)
		currentsong = 1;
}
void GetSearchResult(Node*& head, string song[], int length)
{
	int choice, decision; cout << "\nSearch Results:";
	for (int i = 0; i < length; i++)
		cout << "\n[" << i + 1 << "] " << song[i];
	cout << "\nChoose your Song (1 - " << length << "): ";
	cin >> choice;
	choice--; 
	while (choice < 0 || choice >= length)
	{
		cout << "\nInvalid Number, re-enter another one: ";
		cin >> choice;
		choice--;
	}
	cout << "\n[" << (choice + 1) << "] " << song[choice] << " ? (1 = Delete, 0 = Just Play): ";
	cin >> decision;
	if (decision == 1)
	{
		DeleteSong(head, song[choice]);
		SavePlayListToFile(head, PlayList);

		cout << "\n\"" << song[choice] << "\" Deleted Successfully.\n";
	}
	else 
	{
		cout << "\n\"" << song[choice] << "\" is Now Playing.\n"; 
	}
}
bool SearchSongInYourPlayList(Node* head, string music, int& length, string song[])
{
	Node* current = head;
	char C = tolower(music[0]);
	while (current != NULL)
	{
		string S = current->song;
		if (tolower(S[0]) == C) 
		{
			song[length] = S;
			
			length++;
		}
		current = current->next;
	}
	return (length > 0) ? true : false;
}
string GetCurrentSong(Node* head, int count)
{
	if (head == NULL)
	{
		cout << "\nPlayList is Empty!\n";
		return ""; 
	}
	Node* current = head; 
	while (current != NULL)
	{
		count--;
		if (!count)
		{
			return current->song; 
		}
		current = current->next;
	}
	return "";
}
string PlayCurrentSong(Node* head) 
{
	return GetCurrentSong(head, currentsong);
}
string PlayNextSong(Node*& head)
{
	int count = CountSongs(head);
	if (count == 0) return "";
	currentsong++;
	if (currentsong > count)
		currentsong = 1;

	return GetCurrentSong(head, currentsong);
} 
string PlayPreviousSong(Node* head ) 
{
	if (head == NULL)
	{ 
		cout << "\nYour Library is already Empty\n";
		return "\n<Empty>\n";
	}
	int count = CountSongs(head);

	if (count == 0)
		return "";

	currentsong--;

	if (currentsong < 1)
		currentsong = count;

	return GetCurrentSong(head, currentsong);
}
int CountSongs(Node* head)
{
	int counter = 0;
	while (head != NULL)
	{
		counter++;
		head = head->next;
	}
	return counter; 
}
void SwapEachTwoNodes(Node*& head, Node* node1, Node* node2) 
{
	string song1 = node1->song; 
	string song2 = node2->song;
	if (song1[0] < song2[0]) return;
	Node* prev = node1->prev;
	Node* next = node2->next;
	if (prev != NULL)
		prev->next = node2;
	else head = node2;
	if (next != NULL) next->prev = node1;
	node2->prev = prev; 
	node2->next = node1; 
	node1->prev = node2; 
	node1->next = next;
}
void SortListAlphabetically(Node*& head)
{
	if (head == NULL) return;
	int count = CountSongs(head); 
	for (int i = 0; i < count; i++)
	{
		Node* current = head;
		for (int j = 0; j < count - 1; j++) 
		{
			if (current->next != NULL)
				SwapEachTwoNodes(head, current, current->next);
			current = current->next;
		}
	}
}

void AddSong(Node*& head, string music)
{
	Node* newnode = new Node();
	newnode->song = music;
	if (head == NULL)
	{
		head = newnode;
		head->prev = NULL;
		head->next = NULL;
		return;
	}
	Node* cur = head;
	while (cur->next != NULL)
	{
		cur = cur->next;
	}
	cur->next = newnode;
	newnode->prev = cur;
}


bool IsSongInPlayList(Node* node, string music)
{
	Node* current = node;
	while (current)
	{
		if (current->song == music) 
			return true;

		current = current->next;
	}
	return false;
}


void AddAfterSearch(string song[], int length, Node*& head)
{
	for (int i = 0; i < length; i++)
	{
		cout << "[" << i + 1 << "] " << song[i] << endl;
	}
	int choice, decision;
	cout << "\nChoose your Song from 1 to " << length << ": "; 
	cin >> choice; 
	while (choice<1 || choice>length)
	{
		cout << "\nInValid Choice, Please Enter Another One: ";
		cin >> choice;
	}
	choice--;
	cout << "\nAdd this song? (1 = YES, 0 = Play only): "; 
	cin >> decision;
	if (decision == 1)
	{
		if (!IsSongInPlayList(head,song[choice]))
		{
			AddSong(head, song[choice]);
			SavePlayListToFile(head, PlayList);
			cout << "\n \"" << song[choice] << "\" Added Successfully.\n";
		}
		else
		{
			cout << "\n \"" << song[choice] << "\" already exists.\n";
		}
	}
	
	else
	{ 
		cout << "\n\"" << song[choice] << "\" is Now Playing.\n";
	}
}
bool SearchForSong(string music, Node*& head, int& length, string song[]) 
{
	char C = tolower(music[0]);
	cout << "\nSuggestions:\n"; 
	for (int i = 0; i < row; i++)
		for (int j = 0; j < col; j++)
		{
			string S = arr[i][j]; char c = tolower(S[0]);
			if (C == c) 
			{
				song[length] = S;
				length++; 
			}
		}
	if (length) 
		return true;
	else return false;
}
void DisplayPlayList(Node* head)
{
	cout << "\nALL:\n\n";

	int i = 1;
	while (head != NULL)
	{
		cout << "\n[" << i << "]: " << head->song << endl;
		head = head->next;
		i++;
	}

	if (i == 1)
		cout << "(PlayList is Empty)\n";
}

void AddFavorite(Node*& fav, string music)
{
	Node* newnode = new Node();
	newnode->song = music;
	newnode->favourite = true;

	if (fav == NULL)
	{
		fav = newnode;
		return;
	}

	Node* cur = fav;
	while (cur->next != NULL)
		cur = cur->next;

	cur->next = newnode;
	newnode->prev = cur;
}


void AddFavoutiteScreen(Node* head)
{
	cout << "\n\t\t\t=============================\n";
	cout << "\t\t\t\t ADD Favourite Song";
	cout << "\n\t\t\t=============================\n";

	int choice = 0;

	DisplayPlayList(head);

	cout << "\n\nWhich Song ?  ";
	cin >> choice;
	

	string favsong = GetCurrentSong(head, choice);

	if (!IsSongInPlayList(fav, favsong))
	{
		AddFavorite(fav, favsong);
		SavePlayListToFile(fav, FavoutiteList);
		cout << "\n\n\"" << favsong << "\" Added to your favourites!\n";
	}
	else
	{
		cout << "\n\n\"" << favsong << "\" already exists!\n";
	}
}

void DisplayFavoutiteSongs()
{
	LoadPlayListFromFile(fav, FavoutiteList);

	if (fav == NULL)
	{
		cout << "\n\nFavourite list empty.\n";
		return;
	}

	Node* current = fav;
	int i = 1;

	while (current != NULL)
	{
		cout << "\n[" << i << "]: " << current->song << endl;
		current = current->next;
		i++;
	}
}

void AddSongScreen(Node*& head)
{
	cout << "\n\t\t\t=============================\n"; 
	cout << "\t\t\t\t ADD Song";
	cout << "\n\t\t\t=============================\n"; 
	int choice, length = 0;
	string music, song[100];
	cout << "\n\t\t\tSearch For: ";
	cin >> music;
	if (SearchForSong(music, head, length, song)) 
	{
		AddAfterSearch(song, length, head);
	}
	else 
	{
		cout << "\nNo Results Found!\n";
	}
}
void RemoveSongScreen(Node*& head)
{
	cout << "\n\t\t\t=============================\n";
	cout << "\t\t\t\t Delete Song"; 
	cout << "\n\t\t\t=============================\n"; 
	string music, song[100];
	int choice, length = 0; 
	cout << "\n\t\t\tSearch For: ";
	cin >> music;
	if (SearchSongInYourPlayList(head, music,length,song))
	{
		GetSearchResult(head, song, length);
	}
	else
		cout << "\n\"" << music << "\" is Not EXIST!\N"; 
}
void SearchForSongScreen(Node*& head)
{
	cout << "\n\t\t\t=============================\n"; 
	cout << "\t\t\t\t Search Song Screen"; 
	cout << "\n\t\t\t=============================\n";
	int choice, length = 0;
	string music, song[100];
	cout << "\n\t\t\tSearch For: "; 
	cin >> music;
	if (SearchForSong(music, head, length, song))
	{
		AddAfterSearch(song, length, head); 
	}
	else
	{
		cout << "\nNo Results Found!\n"; 
	}
}
void PlayCurrentSongScreen(Node* head)
{
	cout << "\n\t\t\t=============================\n";
	cout << "\t\t\t\t Current Song";
	cout << "\n\t\t\t=============================\n"; 
	cout << "\n\"" << PlayCurrentSong(head) << "\" is Now Playing.\n";
}
void PlayNextSongScreen(Node*& head)
{
	cout << "\n\t\t\t=============================\n"; 
	cout << "\t\t\t\t Next Song";
	cout << "\n\t\t\t=============================\n";
	string Current = PlayCurrentSong(head); 
	
	cout << "\n\t\tCurrent Song: " << Current << endl;
	cout << "\n\t\tNext Song: "; 
	cout << PlayNextSong(head) << "\n\n";
}
void PlayPreviousSongScreen(Node* head)
{
	cout << "\n\t\t\t=============================\n";
	cout << "\t\t\t\t Previous Song";
	cout << "\n\t\t\t=============================\n"; 
	string Current = PlayCurrentSong(head); 
	cout << "\n\t\tCurrent Song: " << Current << endl; 
	cout << "\n\t\tPrevious Song: " << PlayPreviousSong(head) << "\n\n";
}
void SearchSongPlayListScreen(Node* head)
{
	cout << "\n\t\t\t=============================\n";
	cout << "\t\t\t\t Search Song";
	cout << "\n\t\t\t=============================\n";
	int choice, length = 0;
	string music, song[100]; 
	cout << "\n\t\t\tSearch For: ";
	cin >> music; 
	if (SearchSongInYourPlayList(head, music, length, song))
	{
		GetSearchResult(head, song, length);
	}
	else
	{
		cout << "\nNo Results Found!\n"; 
	}
}
void SortAlphabeticallyScreen(Node*& head) 
{
	cout << "\n\t\t\t=============================\n"; 
	cout << "\t\t\t\t SortAlphabetically "; 
	cout << "\n\t\t\t=============================\n"; 
	SortListAlphabetically(head);
	SavePlayListToFile(head, PlayList);
	cout << "\nPlayList Sorted Successfully.\n";
}
  void MainMenuScreen(Node*& head)
  {
	  while (true) 
	  {
 system("cls");
 cout << "\n\n\t\t\t=====================================================================\n"; 
cout << "\t\t\t\t\t\tMusic PlayList Manager\n";
 cout << "\t\t\t=====================================================================\n";
 cout << "\t\t\t(1) ADD Song\n"; 
cout << "\t\t\t(2) Remove Song\n"; 
cout << "\t\t\t(3) Search For Song\n";
 cout << "\t\t\t(4) Display PlayList\n"; 
cout << "\t\t\t(5) Play Current Song\n"; 
cout << "\t\t\t(6) Next Song\n";
 cout << "\t\t\t(7) Previous Song\n"; 
cout << "\t\t\t(8) Search in Your PlayList\n";
cout << "\t\t\t(9) Sort Alphabetically\n";
cout << "\t\t\t(10) Add Favourite \n";
cout << "\t\t\t(11) Display Favoutirte List\n";
 cout << "\t\t\t(12) Exit\n";
 int choice;
 cout << "\n\t\tEnter your choice: "; 
cin >> choice; 
system("cls");
 switch (choice)
 {
 case 1:
	 AddSongScreen(head); 
 break;
 case 2:
 RemoveSongScreen(head); 
 break;
 case 3:
 SearchForSongScreen(head); 
 break;
 case 4:
 DisplayPlayList(head);
 break;
 case 5:
 PlayCurrentSongScreen(head); 
 break;
 case 6: 
 PlayNextSongScreen(head); 
 break;
 case 7:
 PlayPreviousSongScreen(head); 
 break; 
 case 8:
 SearchSongPlayListScreen(head);
 break;
 case 9:
 SortAlphabeticallyScreen(head);
 break; 
 case 10:
	 AddFavoutiteScreen(head);
	 break;
 case 11:
	 DisplayFavoutiteSongs();
	 break;
 case 12:
	 cout << "\n\t\t\t\tExiting program...\n"; 
	 return;
 }
 cout << "\nPress any key to continue...";
 system("pause>0");
	  }
  }
  int main() 
  {
	  srand((unsigned)time(NULL));

	  Node* head = NULL;

	  LoadPlayListFromFile(head, PlayList);
	  //AddSong(head, "Zebra");
	  //AddSong(head, "Apple");
	  //AddSong(head, "Monkey");
	  MainMenuScreen(head);
	  /*string path = "C:\\Users\\Mohameed Ahmed\\Desktop\\song\\music1.mp3"; 
	  string command = "start \"\" \"" + path + "\"";
	  system(command.c_str());*/
  }