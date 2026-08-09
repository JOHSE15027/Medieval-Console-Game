#pragma once
#include <ostream>
class Building {
  double cost;
  double profit;
  int time_to_build;

public:
  Building();
  Building(double c, double p, int t);
  virtual ~Building() = default;
  virtual double getCost() const;
  virtual double getProfit() const;
  virtual int getTime() const;
  virtual void setCost(double c);
  virtual void setProfit(double p);
  virtual void setTime(int t);
  virtual int getCount() const = 0;
  virtual int getLevel() const = 0;
  virtual void build() = 0;
  virtual void setProperties() = 0;
  virtual void update_build() = 0;
  virtual void print(std::ostream &os) const;
  friend std::ostream &operator<<(std::ostream &os, const Building &b);
};

class House : public Building {
  static int count;
  static int level;
  int pop_per_house;

public:
  House();
  House(double c, double p, int t);
  int getCount() const override;
  int getLevel() const override;
  void setProperties() override;
  void update_build() override;
  void build() override;
  void print(std::ostream &os) const override;
};
