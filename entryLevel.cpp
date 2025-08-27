// ConsoleApplication3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include<string.h>


/*Returns itemPurchased price based on item's name (itemPrefix)*/
int	getItemPrice(char itemPurchased, char itemPrefixes[], int itemPrices[]);


/*Displays items menu*/
int displayMenu(char itemPrefixes[], int itemPrices[], int n);

/*Check for enough budget*/
int	withinBudget(int budget, char itemPurchased, char itemPrefixes[], int itemPrices[]);


/*For purchase item*/
int	purchaseItem(int budget, char itemPurchased, char itemPrefixes[], int itemPrices[]);

/*Check if itemPrefix exists in itemPrefixes array*/
int isItemExists(char itemPrefixes[], char itemPrefix);

/*check if input value is in range  AcceptedItemPrefixes[5]={'A','O','M','P','G'};*/
int isInAcceptetItemPrefixes(char itemPrefix, char AcceptedItemPrefixes[]);// 0 not exists    and 1 for exists


/*checks if string price contains only number chars*/
int myatoi(char price[]);



int N;//global variable for number of fruits


int main(int argc, char* argv[])
{
	char AcceptedItemPrefixes[5] = { 'A','O','M','P','G' };//accepted prefixes

	char price[10] = { '\0' };// string initialization
	char inputBudget[10] = { '\0' };// string initialization
	char charItems[10] = { '\0' };// string initialization	int selectedItemValue,i;  [1][2][\0]   12f
	char answer;
	int i;
	int budget;
	char Input;
	int items;
	char itemPrefix;

	printf("****ITEM PREFIXES****\n");
	printf("A:Apple\n");
	printf("O:Orange\n");
	printf("M:Mango\n");
	printf("P:Pear\n");
	printf("G:Grapes\n");
	printf("***********\n\n");







	printf("* SHOPKEEPER PANEL * \n");
	printf("How many fruit items do you want to add to the shop?\n");//input fruits
	scanf_s("%9s", charItems);//get input in string with max 9 chars  
	while (myatoi(charItems) != 1 || atoi(charItems) > 5)//https://www.tutorialspoint.com/c_standard_library/c_function_atoi.htm
	{
		printf("Enter valid integer for number of fruits less or equal to 5 !!");
		scanf_s("%9s", charItems);

	}
	//myatoi(charItems)==1 && atoi(charItems)<=5))  condition out of loop
	items = atoi(charItems);

	N = items;//update global variable

	int itemPrices[items];
	char  itemPrefixes[items];
	for (i = 0; i < items; i++)//array initilization   with '-' (scores)  [A][O][]
	{
		itemPrefixes[i] = '-';
	}



	for (int i = 0; i < items; i++)//0,1,2,3,
	{

		printf("enter item prefix\n");//dose preffix gia to i-o frouto 
		scanf_s("\n%c", &itemPrefix);//S

		while (isInAcceptetItemPrefixes(itemPrefix, AcceptedItemPrefixes) == 0)// check for valid prefix . When returned 0 means that char is not accepted
		{
			printf("Please enter only these prefixes A,O,M,P,G \n");
			scanf_s("\n%c", &itemPrefix);//Z
		}


		while (isItemExists(itemPrefixes, itemPrefix) != -1)// dont repeat itemPrefix
		{
			printf("item already exists!\n");
			printf("enter item prefix\n");//dose preffix gia to i-o frouto 
			scanf_s("\n%c", &itemPrefix);
		}


		itemPrefixes[i] = itemPrefix;// insert in my array
		printf("enter item (%c) price\n", itemPrefix);
		scanf_s("%9s", price);//get price
		while (myatoi(price) == 0)// check for valid price   
		{
			printf("Enter valid integer for price!!");
			scanf_s("%9s", price);

		}
		itemPrices[i] = atoi(price);//safe conversion to integer. Price string contains only chars ['0'..'9'] 

	}



	printf("\n\n");
	printf("******************************\n\n");
	printf("* CUSTOMER PANEL ***\n");
	printf("Please enter your budget: $");
	scanf_s("%9s", inputBudget);//get inputBudget
	while (myatoi(inputBudget) == 0)// check for valid budget  
	{
		printf("Please enter valid budget!!");
		scanf_s("%9s", inputBudget);

	}
	budget = atoi(inputBudget);//safe conversion to integer. inputBudget string contains only chars ['0'..'9'] 

	printf("\n");







	while (1)
	{
		displayMenu(itemPrefixes, itemPrices, items);// show menu
		printf("Please enter ItemPrefix from the Menu to purchase: \n");
		scanf_s("\n%c", &Input);
		if (withinBudget(budget, Input, itemPrefixes, itemPrices) == 1)//check if within budget
		{
			printf("PURCHASE SUCCESS\n\n");
			budget = purchaseItem(budget, Input, itemPrefixes, itemPrices);// function called for purchased item. Update new budget
		}
		else//  case 1 not listed item and case 2 not enough budget
		{
			printf("PURCHASE FAILED\n Low budget or missing item\n");

		}




		printf("Continue yes or no? (press y/n)\n");
		scanf_s("\n%c", &answer);// Y

		while (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N')// check for correct character y/n
		{
			printf("Not accepted character!\n");
			printf("Please emter ONLY  y/Y  or n/N \n");
			scanf_s("\n%c", &answer);// Y

		}

		//apodektos xaraktiras
	//	answer=='y'  || answer=='Y' ||answer=='n' || answer=='N'



		if (answer == 'y' || answer == 'Y')
		{
			continue;// keep showing menu
		}
		else if (answer == 'n' || answer == 'N')
		{
			printf("Thanks for shopping with us");
			break;//exit while loop
		}

	}




	return 0;
}



int myatoi(char price[])
{
	int i;
	for (i = 0; i < strlen(price); i++)
	{
		if (price[i] < 48 || price[i]>57)
		{
			return 0;
		}
	}
	return 1;
}


int isInAcceptetItemPrefixes(char itemPrefix, char AcceptedItemPrefixes[])
{

	int i;
	for (i = 0; i < 5; i++)
	{
		if (itemPrefix == AcceptedItemPrefixes[i])
		{
			return 1;
		}
	}
	return 0;


}



int displayMenu(char itemPrefixes[], int itemPrices[], int n)
{
	printf("*** SHOP MENU *****\n");
	printf("Item: Price \n");
	int i, sum = 0;
	for (i = 0; i < n; i++)
	{

		printf(" %c    %d\n", itemPrefixes[i], itemPrices[i]);
		sum = sum + itemPrices[i];

	}
	return sum;
}



int	getItemPrice(char itemPurchased, char itemPrefixes[], int itemPrices[])
{
	int i;
	for (i = 0; i < N; i++)
	{
		if (itemPurchased == itemPrefixes[i])
		{
			return itemPrices[i];

		}
	}
	return -1;// no item listed


}

int withinBudget(int budget, char itemPurchased, char itemPrefixes[], int itemPrices[])
{
	int selectedItemValue = getItemPrice(itemPurchased, itemPrefixes, itemPrices);


	if (budget < selectedItemValue || selectedItemValue == -1)
	{
		return 0;		// for failed purchase
	}
	else
	{
		return 1;
	}


}


int	purchaseItem(int budget, char itemPurchased, char itemPrefixes[], int itemPrices[])

{
	int lprice = getItemPrice(itemPurchased, itemPrefixes, itemPrices);
	int rbudget = budget - lprice;
	printf("Purchase details\n ____________________\n");

	printf("Budget was %d\n", budget);
	printf("Item: %c\n", itemPurchased);
	printf("Price: %d$\n", lprice);
	printf("Remaining Budget: %d$\n", rbudget);


	return rbudget;//return the remaining budget after item purchase
}

int isItemExists(char itemPrefixes[], char itemPrefix)
{

	int i = 0;
	for (i = 0; itemPrefixes[i] != '-'; i++)
	{

		if (itemPrefixes[i] == itemPrefix)
		{
			return i;
		}
	}

	return -1;

