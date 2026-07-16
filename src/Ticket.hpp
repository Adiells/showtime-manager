#ifndef TICKET_HPP
#define TICKET_HPP

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

class Scannable {
public:
    virtual std::string scan_code() const = 0;
    virtual bool can_enter(int customer_age) const = 0;
    virtual ~Scannable() = default;
};

class Ticket {
private:
    static std::vector<std::string>* destruction_log_;

protected:
    std::string movie_title_;
    double base_price_;

    static void record_destruction(const std::string& event);

public:
    Ticket(std::string movie_title, double base_price);
    virtual double calculate_price() const = 0;
    virtual void describe(std::ostream& output) const;
    virtual ~Ticket();

    const std::string& get_movie_title() const;

    static void set_destruction_log(std::vector<std::string>* log);
};

class StandardTicket : public Ticket, public Scannable {
private:
    int rating_age_;

public:
    StandardTicket(std::string movie_title, double base_price, int rating_age);
    double calculate_price() const override;
    void describe(std::ostream& output) const override;
    std::string scan_code() const override;
    bool can_enter(int customer_age) const override;
    ~StandardTicket() override;
};

class PremiumTicket final : public Ticket, public Scannable {
private:
    double service_fee_;

public:
    PremiumTicket(std::string movie_title, double base_price, double service_fee);
    double calculate_price() const override;
    void describe(std::ostream& output) const override;
    std::string scan_code() const override;
    bool can_enter(int customer_age) const override;
    ~PremiumTicket() override;
};

const Ticket* highest_value_ticket(const std::vector<std::unique_ptr<Ticket>>& tickets);
std::string read_scan_code(const Scannable& scannable);

#endif
