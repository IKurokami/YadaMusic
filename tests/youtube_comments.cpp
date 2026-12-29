// SPDX-License-Identifier: GPL-3.0-only
#include "youtube.h"
#include <iostream>
int main(int argc,char** argv)try{
    using namespace comments;
    std::atomic_bool cancelled=false;
    Client client(cancelled);
    auto id=argc>1?argv[1]:"jNQXAC9IVRw";
    auto page=client.fetch(id,false,{});
    std::cout<<"Top "<<page.rows.size()<<std::endl;
    if(page.rows.empty()||page.more.empty())return 1;
    auto more=client.fetch(id,false,page.more);
    std::cout<<"Next "<<more.rows.size()<<std::endl;
    if(more.rows.empty()||more.rows[0].text==page.rows[0].text)return 1;
    for(auto& row:page.rows)if(!row.replies.empty()){
        auto replies=client.fetch(id,false,row.replies);
        std::cout<<"Replies "<<replies.rows.size()<<std::endl;
        if(replies.rows.empty())return 1;
        break;
    }
    auto latest=client.fetch(id,true,{});
    std::cout<<"Newest "<<latest.rows.size()<<std::endl;
    return latest.rows.empty()?1:0;
}catch(const comments::Failure& f){std::cerr<<f.message;return 1;}
catch(const std::exception& e){std::cerr<<e.what();return 1;}
