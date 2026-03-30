#include<iostream>
#include<cstdio>
#include<cstring>
#include <sstream>
#include<cmath>

class BaseJudger {
public:
    BaseJudger (size_t time_limit , size_t memory_limit ,
                const char *answer)
                :time_limit_(time_limit),
                memory_limit_(memory_limit),
                score_(0){
    // todo
        if(answer!= nullptr){
            answer_=new char[strlen(answer)+1];
            strcpy(answer_,answer);
        }else{
            answer_=nullptr;
        }
    }

    virtual void Submit (size_t time , size_t memory , const char *output) = 0;

    size_t GetScore () const { return score_; }

    virtual ~BaseJudger () {
        // todo
        if(answer_ != nullptr){
            delete[] answer_;
        }
    };

protected:
    char *answer_;
    const size_t time_limit_;
    const size_t memory_limit_;
    size_t score_;

    virtual bool CheckAnswer (const char *output) const {
        // the output must equal to the answer
        return strcmp(answer_ , output) == 0;
    }
};


class OIJudger : public BaseJudger {
private:
    bool submitted_;

public:
    OIJudger(size_t time_limit, size_t memory_limit, const char* answer)
        : BaseJudger(time_limit, memory_limit, answer), submitted_(false) {}

    bool CheckAnswer(const char *output) const override {
        if (!answer_ || !output) return answer_ == output;

        std::string ans = answer_;
        std::string out = output;
        
        std::stringstream iss(ans);
        std::stringstream oss(out);

        while (true) {
            std::string il, ol;
            bool iss_f = bool(std::getline(iss, il));
            bool oss_f = bool(std::getline(oss, ol));

            if (iss_f == false && oss_f == true) return false;
            if (iss_f == true && oss_f == false) return false;
            
            if (iss_f == false && oss_f == false) break;

            int ipos = il.size() - 1;
            int opos = ol.size() - 1;
            
            while (ipos >= 0 && (il[ipos] == ' ' || il[ipos] == '\r')) ipos--;
            while (opos >= 0 && (ol[opos] == ' ' || ol[opos] == '\r')) opos--;

            std::string ils = il.substr(0, ipos + 1);
            std::string ols = ol.substr(0, opos + 1);

            if (ils != ols) return false;
        }

        return true;
    }
    void Submit(size_t time, size_t memory, const char *output) override {
        if (submitted_) {
            score_ = 0; 
        } else {
            submitted_ = true; 
            if (time <= time_limit_ && memory <= memory_limit_ && CheckAnswer(output)) {
                score_ = 100;
            } else {
                score_ = 0;
            }
        }
    }
};

class ICPCJudger:public BaseJudger {
private:
    

public:


    ICPCJudger(size_t time_limit,size_t memory_limit ,const char* answer):BaseJudger(time_limit,memory_limit,answer){}

    void Submit(size_t time,size_t memory, const char *output) override{
        size_t current_score;
        if(time<=time_limit_ && memory<=memory_limit_ && this->CheckAnswer(output)){
            current_score=100;
        }else{
            current_score=0;
        }

        if (current_score>score_)
        {
            score_=current_score;
        }
        
    }

};

class SpacialJudger:public BaseJudger {
private:
    size_t fullscoretime_;
    size_t fullscorememory_;


public:
    SpacialJudger(size_t time_limit ,size_t memory_limit,size_t fullscoretime,size_t fullscorememory,const char* anwser)
    :BaseJudger(time_limit,memory_limit,anwser),fullscorememory_(fullscorememory),fullscoretime_(fullscoretime){}

    void Submit(size_t time, size_t memory ,const char* output) override{
        size_t currentscore=0;
        if (this->CheckAnswer(output))
        {
            size_t memory_mark=0,time_mark=0;
            if (time>=time_limit_)
            {
                time_mark=0;
            }else if (time<=fullscoretime_)
            {
                time_mark=100;
            }else{
                time_mark=(100*(time_limit_-time)/(time_limit_-fullscoretime_));
            }
            
            if (memory>=memory_limit_)
            {
                memory_mark=0;
            }else if (memory<=fullscorememory_)
            {
                memory_mark=100;
            }else{
                memory_mark=(100*(memory_limit_-memory)/(memory_limit_-fullscorememory_));
            }

            currentscore=floor(time_mark*memory_mark/100);
            
            
        }
        if(currentscore>score_){
            score_=currentscore;
        }
        
    }
};
