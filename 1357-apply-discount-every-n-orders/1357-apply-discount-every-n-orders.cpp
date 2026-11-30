class Cashier {
private:
    int n;
    int discount;
    int count = 0;
    int price[201] = {0};   // price[id] = price of that product

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount) {
        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;
        for (int j = 0; j < product.size(); j++) {
            bill += amount[j] * price[product[j]];
        }

        if (++count == n) {
            count = 0;
            bill = bill * (100 - discount) / 100.0;
        }
        return bill;
    }
};