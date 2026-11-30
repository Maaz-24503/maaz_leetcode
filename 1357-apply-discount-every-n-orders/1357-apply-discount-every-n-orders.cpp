class Cashier {
private:
    int n, curr; 
    double discountMultiplier;
    vector<int> products, prices;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n; this->curr = 0; 
        this->products.resize((*max_element(products.begin(), products.end())) + 1);
        for(int i = 0; i < products.size(); i++) this->products[products[i]] = i;
        this->prices = prices;
        this->discountMultiplier = 1.0 - ((discount * 1.0) / 100.0); 
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        curr++;
        double ans = 0.0;
        for(int i = 0; i < product.size(); i++){
            ans += prices[products[product[i]]] * amount[i];
        }
        if(curr == n){
            curr = 0;
            ans *= discountMultiplier;
        }
        return ans;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */