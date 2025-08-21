/*
********************
Susannah Lyon
Project 2B
CPSC 8140 // Mod 6
Dr. Dan Wooster
20 July 2025
********************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "List.h"
#include "Stock.h"
#include "Market.h"
#include <unistd.h> 
#include <fstream>

#define BUFFER_SIZE 1024
#define MYPORT 7777	// the port users will be connecting to

#define BACKLOG 10	 // how many pending connections queue will hold
#define MAXDATASIZE 80	 // max size of message between client & server

void sigchld_handler(int s) {
	while(waitpid(-1, NULL, WNOHANG) > 0);
}


//function to write money to file
void money_write(float money){
	ofstream outFile("money.txt");
	if (!outFile){
		cerr << "Error opening outfile " << endl;
		return;
	}
	outFile << money;
	outFile.close();
}

//function to read money from file
float money_read(){
	ifstream inFile("money.txt");;
	float money;

	if(!inFile){
		cerr << "Error opening infile" << endl;
	}

	inFile >> money;
	if (inFile.fail()){
		cerr << "Error reading money from infile" << endl;
	}

	inFile.close();
	return money;
}


int main(void)
{
	int sockfd, new_fd;  			// listen on sock_fd, new connection on new_fd
	struct sockaddr_in my_addr;	// my address information
	struct sockaddr_in their_addr; // connector's address information
	socklen_t sin_size;
	struct sigaction sa;
	int yes=1;
	char buf[MAXDATASIZE];

	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
		perror("socket");
		exit(1);
	}

	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) == -1) {
		perror("setsockopt");
		exit(1);
	}
	
	my_addr.sin_family = AF_INET;		 // host byte order
	my_addr.sin_port = htons(MYPORT);	 // short, network byte order
	my_addr.sin_addr.s_addr = INADDR_ANY; // automatically fill with my IP
	memset(my_addr.sin_zero, '\0', sizeof my_addr.sin_zero);
		
	Market ServerMarket;
	int n;
	float server_balance = 0;	
	ServerMarket.readStockFile();
	string marketStock = ServerMarket.showStocks();
	float available_money = 10000.00; // create var for acct balance
	string sym;
	int quantity;
	int nextDayNumber;

	money_write(server_balance);
	
	printf("\nI am the marketserver and I have : $%.2f and the following "
		"stocks: \n-------------------\n%s-------------------\n",
		server_balance, marketStock.c_str());

	if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof my_addr) == -1) {
		perror("bind");
		exit(1);
	}

	if (listen(sockfd, BACKLOG) == -1) {
		perror("listen");
		exit(1);
	}

	sa.sa_handler = sigchld_handler; // reap all dead processes
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (sigaction(SIGCHLD, &sa, NULL) == -1) {
		perror("sigaction");
		exit(1);
	}

	while(1) {  // main accept() loop
		sin_size = sizeof their_addr;
		if ((new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &sin_size)) == -1) {
			perror("accept");
			continue;
		}

	if (!fork()) { // this is the client process
		close(sockfd); // client doesn't need the listener
	
	//bzero(buf,MAXDATASIZE);	
	int numbytes;
	
	if ((numbytes=recv(new_fd, buf, MAXDATASIZE, 0)) == -1) {
		perror("recv");
		exit(1);
	}
    
	// Confirm data was received
	if (numbytes <= 0) {
   	 cerr << "No data received from client.\n";
    	close(new_fd);
    	continue;
	}

	buf[numbytes] = '\0'; // Null-terminate the buffer
	char* token = strtok(buf, " ");
	if (token == nullptr) {
   	 cerr << "Failed to parse symbol from client request." << endl;
   	 exit(1);
	}
	
	sym.assign(token);  // first token = ticker symbol

	token = strtok(NULL, " ");
	if (token == nullptr) {
   	 cerr << "Failed to parse quantity." << endl;
    	exit(1);
	}
	try {
   	quantity = std::stoi(token); // second token = quantity
	} 
	catch (...) {
   	cerr << "Failed to convert quantity.\n";
    	exit(1);
	}

	token = strtok(NULL, " ");
	if (token == nullptr) {
   	cerr << "Failed to parse available money." << endl;
    	exit(1);
	}
	try {
   	available_money = std::stod(token); // third token = available_money
	} 
	catch (...) {
   	cerr << "Failed to convert available money.\n";
    	exit(1);
	}

	cout << "Market Server: Market received request for "
   	<< quantity << " shares of " << sym
      << " for up to $" << fixed << setprecision(2)
		<< available_money << endl;

   //at this point, the server has stored the ticket, quant, and 
   // avail money to purchase a stock
   // now want to look up the stock to compare all of these metrics
    
   Stock * foundStock;
    
   //make sure it exists
   foundStock = ServerMarket.getStockBySymbol(sym);
   if (foundStock == nullptr){
   	//the stock is not in the Market
     	cout << "marektServer: Market does not contain " << sym << endl;
     	char notfound_str[80] = "0@0.00:NULL:No such stock";
      n = strlen(notfound_str);
      send(new_fd, notfound_str, n, 0);
      exit(0);
   }   

	//compare the quant requested to the quant avail
	int quantAvailable = foundStock->getQuantity();
	if (quantity > quantAvailable){
		cout << "Market has only "<< quantAvailable << " shares available; "
			"selling quantity available" << endl;
    
		//update the quantity to what can be bought
		quantity = quantAvailable;
	}   

	//compare avail_money to the price of the purchase
	float stockPrice = foundStock->getPrice();
	float totalExpense = (quantity * stockPrice);
	if (available_money < totalExpense){
		quantity = (available_money / stockPrice);
		cout << fixed << setprecision(2) << "Cost is $" << totalExpense <<
			" but client has only $" << available_money
			<< "; selling " << quantity << endl;

		//update the values based off of what can be bought
		totalExpense = (quantity * stockPrice);
	}
	//updarte the server balance for the market
      
	server_balance = money_read();
	server_balance = server_balance + totalExpense;
	money_write(server_balance);

	//confirmation
	cout << fixed << setprecision(2) << "Market Server: Confirming "
		<< quantity << " shares @ " << stockPrice << " of "
		<< sym << ": " << foundStock->getName()
		<<" for $" << totalExpense << endl << endl;
      
	// need to update the client with the purchase outcome
   // format num_sold@cost_per_share:ticker:full_name_of_stock
  	ostringstream purchase_string;
 	purchase_string << quantity << "@" << stockPrice << ":" << sym 
  		<< ":" << foundStock->getName();

	//buffer for the string
	char purchase_buff[80];

	// send to client 
	strncpy(purchase_buff, purchase_string.str().c_str(), 
	sizeof(purchase_buff) -1);
	purchase_buff[sizeof(purchase_buff) - 1] = '\0';

	n = strlen(purchase_buff);
	//write(fd_top[1], purchase_buff, n);

	if (send(new_fd, purchase_buff, n, 0) == -1){
		perror ("server send");
	}
    
	//wait for client to exit
	sleep(1);

	server_balance = money_read();
	//update the stock market and then display the new quants
	int finalQuant = quantAvailable - quantity;
	ServerMarket.getStockBySymbol(sym)->setQuantity(finalQuant);
	ServerMarket.readStockFile();
	string updatedStock = ServerMarket.showStocks();
	cout << "I am the server and I have : $" << fixed << setprecision(2) << 
		server_balance << " and the following stocks: " << endl
		<< "-------------------" << endl << updatedStock.c_str()
		<< "-------------------" << endl << endl;

	//increment the day
	nextDayNumber = ServerMarket.nextDay();

	// now write to a new file
	ServerMarket.writeStockFile(nextDayNumber);

	close(new_fd);
	exit(0);
	}
	
//	close(new_fd);  // server doesn't need this
	}

	return 0;
}
