//create a stack application with class using linked list
#include <bits/stdc++.h>
#include<iostream>
#include<stack>
using namespace std;

//create a node that have data and next address
class Node
{
    public:
    string data;
    Node *next;
};

// create Linked list class head->node2->node3->tail
class Linkedlist {
	
	 
	Node* head;
	Node* node2;
	Node* node3;
	Node* tail;

public:
//set node as null since no data yet
	Linkedlist()
	 { 
	head = NULL;
	node2 = NULL;
	node3 = NULL;
	tail = NULL;
	 }
/*********function class***********/

	int precedence (char opr);//precedence function for convertToPostfix()
	void Getinfix(string infx); //store the infix expression from ,ain function	
	string convertToPostfix(string infx) ;//result of convert store in pfx	
	void showInfix(string infx);//output the infix expression
	void showPostfix(string infx);//output the postfix expression

};

/********* function define outside class ***********/
int Linkedlist::precedence (char opr){
	if(opr == '+' || opr =='-')
        return 1;
 
    if(opr == '*' || opr =='/')
        return 2;
 
    if(opr == '^')
        return 3;

    return 0;
}

void Linkedlist::Getinfix(string infx){
	
    Node* new_node = new Node();
    new_node->data = infx;
    new_node->next = head;
    head = new_node;
	//cout<<"infix expression is : "<<new_node->data<<endl;
}

string Linkedlist::convertToPostfix(string infx){
	int i = 0;
    string pfx = "";
    // using inbuilt stack< > from C++ stack library
    stack <int>s;
	int sym=infx[i];
    while(infx[i]!='\0')
    {
        // if operand add to the postfix expression
        if(infx[i]>='a' && infx[i]<='z'|| infx[i]>='A'&& infx[i]<='Z')          
        {
            pfx += infx[i];
            i++;
        }
        // if opening bracket then push the stack
        else if(infx[i]=='(')
        {
            s.push(infx[i]);
            i++;
        }
        // if closing bracket encounted then keep popping from stack until 
        // closing a pair opening bracket is not encountered
        else if(infx[i]==')')
        {
            while(s.top()!='('){
                pfx += s.top();
                s.pop();
            }
            s.pop();
            i++;
        }
        else            
        {
            while (!s.empty() && precedence(infx[i]) <= precedence(s.top())){
                pfx += s.top();
                s.pop();
            }
            s.push(infx[i]);
            i++;
        }
    }
    while(!s.empty()){
        pfx += s.top();
        s.pop();
    }
 Node* new_node = new Node();
    new_node->data = pfx;
    new_node->next = head;
    head = new_node;

    //cout << "Postfix is : " << new_node->data<<endl; //it will print postfix conversion  
    return pfx;
}
void Linkedlist::showInfix(string infx){
	
	 Node* new_node = new Node();
    new_node->data = infx;
    new_node->next = head;
    head = new_node;
	cout<<"infix expression is : "<<new_node->data<<endl;
}
void Linkedlist::showPostfix(string infx){
	
	string pfx;
	pfx=infx;
	 Node* new_node = new Node();
    new_node->data = pfx;
    new_node->next = head;
    head = new_node;
	cout<<"postfix expression is : "<<new_node->data<<endl;
}


/*********main function********/
int main(){
	 
	string infx;
	int ch;
	Linkedlist s;
    
    do{
	cout<<"enter an infix expression: ";
	cin>>infx;
	
	s.Getinfix(infx);
	string x=s.convertToPostfix(infx);
	string z=x;
	s.showInfix(infx);
	s.showPostfix(z);

    cout<<"continue ? 1 for yes 0 for no ";
	cin>>ch;
	}
	while(ch==1);
	return 0;	//to stop the program
}
