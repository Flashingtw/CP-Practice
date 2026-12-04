#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    string s;
    while(cin>>s){
        stack<int> st;
        for(char c:s){
            if(c=='('||c=='['||c=='{'){
                st.push(c);
            }
            else{
                char b=' ';
                if(!st.empty()) b=st.top();
                st.push(c);
                if(b=='('&&c==')'||(b+2==c)){
                    st.pop();
                    st.pop();
                }
            }
        }
        if(st.empty()) cout<< "yes" << '\n';
        else cout << "no" << '\n';
    }
}