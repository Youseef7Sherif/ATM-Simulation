#include <bits\stdc++.h>
#include <conio.h>
#include<windows.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
using namespace std;
class ATM {
	int n_of_attempts;
	double balance;
	double deposit;
	double withdraw;
	const int password=1401;
	int choice;
public:

	ATM() {
		n_of_attempts = 1;
		balance = 2000;
		deposit = withdraw = choice = 0;
		cout << "                                                        welcome                 \n\n";
		PlaySound(TEXT("elearning-phrases-welcome-female-SBA-300282993-preview.wav"), NULL, SND_FILENAME | SND_SYNC);
	}

	~ATM(){
		deposit = withdraw = choice = 0;
	}

	void display() {
		cout << "\n                                    ";
		cout << " ***                menu                ***" << endl << endl;
		cout << "                                    ";
		cout << "1:Account inquiry" << "\t\t\t";
		cout << "2:withdraw" << endl << endl;
		cout << "                                    ";
		cout << "3:deposit" << "\t\t\t\t";
		cout << "4:exit" << endl<<endl;
		cout << "if you want to exit at any time enter -1" << endl;
	}

	void timer() {
		Sleep(2000);
	}

	void waiting() {
		void clear_screen(); {system("cls"); }
		cout << "please wait a moment \n\n";
		timer();
		void clear_screen(); {system("cls"); }
	}

	void complaint() {
		void clear_screen(); {system("cls"); }
		cout << "Do you have a complaint about the service ?\n1:yes\n2:no\n";
		int choice;
		string complaint;
		cin >> choice;
		waiting();
		if (choice == 1) {
			cout << "Enter your complaint: \n";
			cin >> complaint;
			waiting();
			cout << "We are sorry , your problem will be resolved as soon as possible \n";
			PlaySound(TEXT("WhatsApp-Audio-2023-12-20-at-21.43.46_bfece41a.wav"), NULL, SND_FILENAME | SND_SYNC);
			timer();
			void clear_screen(); {system("cls"); }
		}
	}

	void notenough() {
		waiting();
		waiting();
		cout << " sorry your balance is insufficient ";
		timer();
		exit();
	}

	void money_counting_sound() {
		timer();
		void clear_screen(); {system("cls"); }
		cout << "please wait a moment \n";
		PlaySound(TEXT("Money-Counter-Sound-Effect.wav"), NULL, SND_FILENAME | SND_SYNC);
		void clear_screen(); {system("cls"); };
	}

	void receipt() {
		int choice;
		cout << "  Do you want a receipt ?\n1:yes\n2:no\n *note if yes 1 pound will be deducted* \n";
		cin >> choice;
		waiting();
		if (choice == 1 && balance >= 1) {
			balance--;
			cout << "please wait a moment \n";
			PlaySound(TEXT("cashierreceiptservo-107601.wav"), NULL, SND_FILENAME | SND_SYNC);
			void clear_screen(); {system("cls"); }
			cout << "please take your receipt \n";
			timer();
			void clear_screen(); {system("cls"); }
		}
		else if (choice == 1 && balance < 1) {
			cout << " sorry, your balance is insufficient to print receipt \n";
		}
	}
	            //end receipt
	int pass() {
		const char MASK_CHAR = '*';
		const int MAX_PASSWORD_LENGTH = 4;
		char password[MAX_PASSWORD_LENGTH + 1];
		// +1 for null terminator
		int passwordLength = 0;
		while (true) {
			char ch = _getch();
			// Break the loop if the user presses Enter
			if (ch == '\r')
				break;
			// Ignore non-printable characters
			//if (ch < 32 || ch > 126)
				//continue;
			// Handle backspace
			if (ch == '\b') {
				if (passwordLength > 0) {
					--passwordLength;
					cout << "\b \b";
					// Erase the last character
				}
			}
			else if (passwordLength < MAX_PASSWORD_LENGTH) {
				password[passwordLength] = ch;
				++passwordLength;
				cout << MASK_CHAR;
				// Display a mask character
			}
		}
		password[passwordLength] = '\0';
		// Null-terminate the password
		string password_user = password;
		if (n_of_attempts == 3 && password_user != "1401") {
			n_of_attempts++;
			waiting();
			exit();
		}
		else if (password_user == "1401") {  }
		else {
			n_of_attempts++;
			waiting();
			system("color 4f");
			cout << "wrong password please try again\n";
			PlaySound(TEXT("159097073-please-enter-your-password-mal.wav"), NULL, SND_FILENAME | SND_SYNC);
			pass();
		}
	}
	            // end pass 
	int Select_the_transaction() {
		int  another_transaction;
		cout << " please enter your password:  ";
		PlaySound(TEXT("159097073-please-enter-your-password-mal.wav"), NULL, SND_FILENAME | SND_SYNC);
		pass();
		if (n_of_attempts == 4) { return 0; }
		waiting();
		system("color 2f");
		PlaySound(TEXT("interface-welcome-131917.wav"), NULL, SND_FILENAME | SND_SYNC);
		void clear_screen(); { system("cls"); }
		display();
		cout << "\n please enter your choice " << endl;
		cin >> choice;
		waiting();
		while (choice||1) {
			switch (choice) {
			case 1: accountInquiry();
				break;
			case 2: Withdraw();
				break;
			case 3: Deposit();
				break;
			case 4: exit();
				break;
			case -1: exit();
				break;
			default:
				cout << "Invalid choice. Please try again." << endl;
				display();
				cin >> choice;
				waiting();
				continue;
			}
			if (choice == 4 || choice == -1) break;
			void clear_screen(); {system("cls"); }
			cout << "do you want something else\n1:yes\n2:no\n";
			cin >> another_transaction;
			if (another_transaction == 2||another_transaction==-1) {
				waiting();
				if(another_transaction==2)complaint();
				exit();
				break;
			}
			else {
				waiting();
				display();
				cout << "\n please enter your choice " << endl;
				cin >> choice;
				waiting();
			}
		}
	}
	          //end process
	void accountInquiry() {
		cout << "  your balance =  " << balance << " EGP  " << endl;
		receipt();
	}
	        //end accountInquiry
	int Withdraw() {
		cout << "  your balance =  " << balance << " EGP " << endl;
		cout << " please enter the amount you want to withdraw and ATM has (20 EGP, 50 EGP, 100 EGP and 200 EGP) only\n Note the maximum limit to withdraw is 8000 EGP " << endl;
		cin >> withdraw;
		if (withdraw == -1) {
			exit();
			choice = -1;
			return 0;
		}
		if (withdraw <= balance) {
			double money_deducted_from_account = withdraw;
			while (money_deducted_from_account ||1) {
				while (money_deducted_from_account > 8000 || money_deducted_from_account < 20) {
					waiting();
					cout << " please enter the amount you want to withdraw again \n";
					cin >> withdraw;
					if (withdraw == -1) {
						exit();
						choice = -1;
					}
					money_deducted_from_account = withdraw;
				}
				if (money_deducted_from_account > balance) {
					notenough();
					choice = -1;
					return 0;
				}
				else if (money_deducted_from_account >= 200) { money_deducted_from_account -= 200; }
				else if (money_deducted_from_account >= 100) { money_deducted_from_account -= 100; }
				else if (money_deducted_from_account >= 50) { money_deducted_from_account -= 50; }
				else if (money_deducted_from_account >= 20) { money_deducted_from_account -= 20; }
				if (money_deducted_from_account == 0) { break; }
			}
			balance -= withdraw;
			waiting();
			waiting();
			cout << " Now your balance =  " << balance << " EGP  " << endl;
			receipt();
			cout << " please take your visa \n\n";
			PlaySound(TEXT("mixkit-security-facility-breach-alarm-994.wav"), NULL, SND_FILENAME | SND_SYNC);
			timer();
			money_counting_sound();
			cout << " please take your money  " << endl;
			timer();
			timer();
			void clear_screen(); {system("cls"); };
			complaint();
			cout << "\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t    *****************************\n";
			cout << "\t\t\t\t          * thank you for dealing with us *   \n ";
			cout << "\t\t\t\t\t    *****************************\n\n\n\n\n\n\n\n\n\n\n\n";
			PlaySound(TEXT("193689448-thank-you-and-goodnight-2.wav"), NULL, SND_FILENAME | SND_SYNC);
		}
		else notenough();
		choice = -1;
	}
            	//end withdraw
	int Deposit() {
		bool Test = 1;
		cout << "  your balance =  " << balance << " EGP  " << endl;
		cout << "  please enter the amount you want to deposit and ATM don*t accept anything else (20 EGP, 50 EGP, 100 EGP and 200 EGP)\n Note the maximum limit to deposit is 8000 EGP \n ";
		cin >> deposit;
		if (deposit == -1) {
			exit();
			choice=-1;
			return 0;
		}
		double money_deposited_into_account = deposit;
		waiting();
		while (money_deposited_into_account) {//not oring with 0 because he will not put 0 money in deposit drawer
			if (money_deposited_into_account > 8000 || money_deposited_into_account < 20) {
				
				if (money_deposited_into_account > 8000) {
					deposit -= money_deposited_into_account;
					money_counting_sound();
					cout << "please take your money  " << endl;
					PlaySound(TEXT("FM9B3TC-alarm.wav"), NULL, SND_FILENAME | SND_SYNC);
					timer();
					void clear_screen(); {system("cls"); }
					break;
				}
				else if (money_deposited_into_account < 20) {
					Test = 0;//if he enter amont that fit with amount that doesnot fit like 515 2025 580 etc... to doesnot play sound twice  
					deposit -= money_deposited_into_account;
					money_counting_sound();
					cout << "please take your invalid money  " << endl;
					PlaySound(TEXT("FM9B3TC-alarm.wav"), NULL, SND_FILENAME | SND_SYNC);
					timer();
					break;
				}
			}
			else if (money_deposited_into_account >= 200) { money_deposited_into_account -= 200; }
			else if (money_deposited_into_account >= 100) { money_deposited_into_account -= 100; }
			else if (money_deposited_into_account >= 50) { money_deposited_into_account -= 50; }
			else if (money_deposited_into_account >= 20) { money_deposited_into_account -= 20; }
			if (money_deposited_into_account == 0) { break; }
		}
		if (deposit <= 8000 && deposit >= 20)
		{
			if (Test) { money_counting_sound(); }
			balance += deposit;
		}
		void clear_screen(); {system("cls"); }
		cout << " Now your balance =  " << balance << " EGP  " << endl;
		receipt();
	}
	           //end deposit
	void exit() {
		void clear_screen(); {system("cls"); }
		if (n_of_attempts == 4) {
			cout << "\n\n\n\n\n\n\n\n\n\n\n       Exceed login attempts . For security , your card is suspended . Please contact your bank for assistance .\n\n\n\n\n\n\n\n\n\n\n" << endl;
			PlaySound(TEXT("WhatsApp-Audio-2024-02-27-at-20.15.25_4ea39b93.dat.wav"), NULL, SND_FILENAME | SND_SYNC);
			timer();
		}
		else {
			cout << " please take your visa \n\n\n\n";
			PlaySound(TEXT("mixkit-security-facility-breach-alarm-994.wav"), NULL, SND_FILENAME | SND_SYNC);
			timer();
			void clear_screen(); {system("cls"); }
			cout << "\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t    *****************************\n";
			cout << "\t\t\t\t          * thank you for dealing with us *   \n ";
			cout << "\t\t\t\t\t    *****************************\n\n\n\n\n\n\n\n\n\n\n\n";
			PlaySound(TEXT("193689448-thank-you-and-goodnight-2.wav"), NULL, SND_FILENAME | SND_SYNC);
		}
	}
	           //end exit
 };
int main()
{
	system("color F0");
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	ATM opp;
	opp.Select_the_transaction();
	return 0;
}