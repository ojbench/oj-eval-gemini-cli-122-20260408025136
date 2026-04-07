#ifndef MEMO_HPP
#define MEMO_HPP

#include "event.h"
#include <iostream>

inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  return NotifyLateEvent::GetNotification(n) + generator_(n);
}

class Memo {
 public:
  Memo() = delete;

  Memo(int duration) : duration_(duration), current_time_(1) {
    heads_ = new Node*[duration_ + 1];
    tails_ = new Node*[duration_ + 1];
    for (int i = 0; i <= duration_; ++i) {
      heads_[i] = nullptr;
      tails_[i] = nullptr;
    }
  }

  ~Memo() {
    for (int i = 0; i <= duration_; ++i) {
      Node* curr = heads_[i];
      while (curr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
      }
    }
    delete[] heads_;
    delete[] tails_;
  }

  void AddEvent(const Event *event) {
    if (const NormalEvent* ne = dynamic_cast<const NormalEvent*>(event)) {
      AddToList(ne->GetDeadline(), event);
    } else if (const NotifyBeforeEvent* nbe = dynamic_cast<const NotifyBeforeEvent*>(event)) {
      AddToList(nbe->GetNotifyTime(), event);
    } else if (const NotifyLateEvent* nle = dynamic_cast<const NotifyLateEvent*>(event)) {
      AddToList(nle->GetDeadline(), event);
    }
  }

  void Tick() {
    if (current_time_ > duration_) return;
    Node* curr = heads_[current_time_];
    while (curr) {
      const Event* event = curr->event;
      if (!event->IsComplete()) {
        if (const NormalEvent* ne = dynamic_cast<const NormalEvent*>(event)) {
          std::cout << ne->GetNotification(0) << std::endl;
        } else if (const NotifyBeforeEvent* nbe = dynamic_cast<const NotifyBeforeEvent*>(event)) {
          if (current_time_ == nbe->GetDeadline()) {
            std::cout << nbe->GetNotification(1) << std::endl;
          } else {
            std::cout << nbe->GetNotification(0) << std::endl;
            AddToList(nbe->GetDeadline(), event);
          }
        } else if (const NotifyLateEvent* nle = dynamic_cast<const NotifyLateEvent*>(event)) {
          int n = (current_time_ - nle->GetDeadline()) / nle->GetFrequency();
          std::cout << nle->GetNotification(n) << std::endl;
          AddToList(current_time_ + nle->GetFrequency(), event);
        }
      }
      Node* next = curr->next;
      delete curr;
      curr = next;
    }
    heads_[current_time_] = nullptr;
    tails_[current_time_] = nullptr;
    current_time_++;
  }

 private:
  struct Node {
    const Event* event;
    Node* next;
    Node(const Event* e) : event(e), next(nullptr) {}
  };

  Node** heads_;
  Node** tails_;
  int duration_;
  int current_time_;

  void AddToList(int time, const Event* event) {
    if (time > duration_ || time < 1) return;
    Node* node = new Node(event);
    if (!heads_[time]) {
      heads_[time] = node;
      tails_[time] = node;
    } else {
      tails_[time]->next = node;
      tails_[time] = node;
    }
  }
};
#endif
