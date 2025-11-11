#include<iostream>
#include<string>
#include<ctime>
using namespace std;
//=====QUAN LY CONTAINER CANG BIEN=====


//==CAU TRUC CONTAINER==
struct Container{
	int id;           //ma container
	string owner;     //ten chu container
	string content;   //loai hang
	double weight;    //trong luong
	time_t timeIn;       //thoi gian vao
	time_t timeOut;      //thoi gian ra
};
//==CAU TRUC NODE==
struct Node{
	Container data;
	Node *next;
};
//QUEUE:HANG DOI KHI BAI DAY
struct Queue{
	Node *head,*tail;
	int size;
	Queue();
	bool deQueue(Container &out);//xoa con
	void enQueue(Container x);//them con
	bool emptyQueue();//ktra rong
	void showQueue()const;//show danh sach
};
Queue::Queue(){
	head=tail=NULL;
	size=0;
}
void Queue::enQueue(Container x){
	Node *p=new Node();
	p->data=x;
	p->next=NULL;
	if(head==NULL){
		head=tail=p;
	}else{
		tail->next=p;
		tail=p;
	}size++;
}
bool Queue::deQueue(Container &out){
	if(head==NULL){
		return false;
	}else{
		Node*p=head;
		out=p->data;
		head=head->next;
		if(head==NULL){
			tail=NULL;
		}
		size--;
		delete p;
		return true;
	}
}
bool Queue::emptyQueue(){
	if(head==NULL){
		return 1;
	}else{
		return 0;
	}
}
void Queue::showQueue() const {
	Node*p=head;
	if(p==NULL){ 
	   cout<<"trong!";
	}else{
		while(p!=NULL){
			cout<<p->data.id;
			if(p->next!=NULL){
				cout<<"->";
			}
			p=p->next;
		}
		cout<<"\n";
	}
}
//STACK:CHONG CONTAINER TRONG BAI
struct Stack{
	Node *head;
	int size;
	Stack();
	bool popStack(Container &out);
	void pushStack(Container x);
	bool emptyStack();
	void showStack() const;
};
Stack::Stack(){
	head=NULL;
	size=0;
}
void Stack::pushStack(Container x){
	Node *p=new Node();
	p->data=x;
	p->next=NULL;
	if(head==NULL){
		head=p;
	}else{
		p->next=head;
		head=p;
	}size++;
}
bool Stack::popStack(Container &out){
	if(head==NULL){
		return false;
	}else{
		Node*p=head;
		out=p->data;
		head=head->next;
		delete p;	
		size--;
		return true;
	}
}
bool Stack::emptyStack(){
	if(head==NULL){
		return 1;
	}else{
		return 0;
	}
}
void Stack::showStack() const{
	Node*p=head;
	if(p==NULL){ 
	   cout<<"trong! || ";
	}else{
		while(p!=NULL){
			cout<<p->data.id;
			if(p->next!=NULL){
				cout<<"->";
			}
			p=p->next;
		}
	}cout<<"\n";
}

//MANAGER==QUAN LY TOAN BO HOAT DONG BAI CHUA==
class Manager{
	private:
		Stack array[2];
		Queue q;
		Container c;
	public:
		Manager();//khoi tao
		Container inputContainer();//nhap thong tin container
		void addContainer(Container &c);//them container vao bai
		void addSucceed();
		void removeContainer();//xuat contaiter
		int findId(int x) const;//tim container can xuat
		void showContainer()const;//show 1 container tu id nhap vao
		void showArray() const;//show bai chua va hang doi
		
};
Manager::Manager(){	
}
//Nhap thong tin container
Container Manager::inputContainer(){
	cout<<"====Moi nhap thong tin container!====\n";
	cout<<"Nhap ma container: ";
	    cin>>c.id;
	    cin.ignore();
	cout<<"Nhap ten chu hang: "; 
	    getline(cin,c.owner);
	cout<<"Nhap ten loai hang: ";
	    getline(cin,c.content);
	do{
		cout<<"Nhap trong luong (tan): "; cin>>c.weight;
	}while(c.weight<=0);
	c.timeIn=time(NULL);
	c.timeOut=time(0);
	return c;
}
//Them container vao bai
void Manager::addContainer(Container &c){
	for(int i=0;i<2;i++){
		if(array[i].size<3){
			array[i].pushStack(c);
			cout<<"\n->Container "<<c.id<<" da vao chong "<<i+1<<"!\n";
			cout<<"Thoi gian vao: "<<ctime(&c.timeIn);
			return;
		}
	}
	q.enQueue(c);
	cout<<"\n\n->Bai day, container "<<c.id<<" vao hang doi!\n";
}
void Manager::addSucceed(){
	Container c=inputContainer();
	addContainer(c);
}
//Tim container can xuat
int Manager::findId(int x) const {
    for(int i=0;i<2;i++) {
        Node *p=array[i].head;   
        while (p!=NULL) {
            if (p->data.id==x){
            	return i;
			}
            p=p->next;    
        }
    }
    return -1;
}
//Xuat conatainer khoi bai
void Manager::removeContainer(){
	int temp;
	cout<<"Nhap id container can xuat:";
	cin>>temp;
	int x=findId(temp);
	if(x==-1){
	    cout<<"\n->Khong tim thay container trong bai!";
	    return;
    }
	Stack tempStack;
	Container out;
	bool removed=false;
	while(array[x].popStack(out)==1){
		if(out.id==temp){
			removed=true;
			out.timeOut=time(NULL);
			long long s=out.timeOut-out.timeIn;
			long long money=out.timeOut-out.timeIn;
			//chuyen time
			int day=s/86400;
			s=s%86400;
			int hour=s/3600;
			s=s%3600;
			int minute=s/60;
			s=s%60;
			int second=s;
			
			cout<<"->Container "<<out.id
			    <<" cua "<<out.owner
			    <<" tai chong "<<x+1<<" da duoc xuat !\n";
			cout<<"Container "<<out.id<<" xuat bai luc: "
			    <<ctime(&out.timeOut);
			cout<<"Thoi gian luu bai la: ";
			cout<<day<<" ngay, "<<hour<<" gio, "
			    <<minute<<" phut, "<<second<<" giay.\n";
			cout<<"So tien phai tra la: "<<money*10000<<" vnd!";
			break;
		}tempStack.pushStack(out);
	}
	//them container tu chong tam tro lai bai
	while(tempStack.popStack(out)==true){
		array[x].pushStack(out);
	}
	//neu hang doi co container th́ them vao chong vua xuat
	if(removed==true && q.emptyQueue()==0){
		q.deQueue(out);
		array[x].pushStack(out);
	}
}
//show 1 container khi nhap id
void Manager::showContainer()const{
	int x;
	cout<<"Nhap id Container can xem ->";
	cin>>x;
	int i;
    for(i=0;i<2;i++) {
        Node *p=array[i].head;   
        while (p!=NULL) {
            if (p->data.id==x){
            	cout<<"\n===Thong tin container "<<p->data.id<<"!===\n"
				    <<"Ten chu Container: "<<p->data.owner<<endl
            	    <<"Loai hang: "<<p->data.content<<endl
            	    <<"Trong luong: "<<p->data.weight<<" tan"<<endl
            	    <<"Thoi gian vao: "<<ctime(&p->data.timeIn);
            	return;
			}
            p=p->next;    
        }
    }
    cout<<"->Container khong co trong bai!";
}
void Manager::showArray() const{
	cout<<"==========BAI CHUA==========\n";
	for(int i=0;i<2;i++){
		cout<<"Chong "<<i+1<<": ";
		array[i].showStack();
	}
cout<<"\n----------------------------";
	cout<<"\nHANG DOI : ";
	q.showQueue();
}
int main(){
	system("color 0B");
	Manager n;
	int choice;
	cout<<">>>>>>>>>> CHAO MUNG DEN VOI CANG CONATAINER <<<<<<<<<<";
	cout<<endl<<"=======================================================";
	do{
		cout<<"\n\n<~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~>"
		    <<"\n1:THEM CONTAINER VAO BAI CHUA."
		    <<"\n2:XUAT CONTAINER RA KHOI BAI CHUA."
		    <<"\n3:XEM TRANG THAI BAI CHUA."
		    <<"\n4:XEM THONG TIN CONTAINER (MOI NHAP ID)."
		    <<"\n5:THOAT."
		    <<"\n<~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~>"
		    <<"\nMOI CHON!(1-5) -->";
		cin>>choice;
		cout<<endl;
	switch(choice){
		case 1:
			n.addSucceed();
			break;
		case 2:
			n.removeContainer();
			break;
		case 3:
			n.showArray();
			break;
		case 4:
			n.showContainer();
			break;
		case 5:
			continue;
	}
	}while(choice!=5);
	return 0;
}
