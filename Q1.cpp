#include <stdio.h>

double calculateRepayment(double loan, double interestRate, int years, double installment, double extraPayment, int year) {
    if (years <= 0 || loan <= 0.0) {
        if (loan < 0.0) loan = 0.0;
        return 0.0; 
    }

    loan = loan * (1.0 + interestRate);

    double payment = installment + extraPayment;
    if (payment > loan) {
        payment = loan;
        loan = 0.0;
    } else {
        loan -= payment;
    }

    printf("Year %d: Remaining loan = %.2f (paid %.2f this year)\n", year, loan, payment);

    double laterPayments = calculateRepayment(loan, interestRate, years - 1, installment, extraPayment, year + 1);

    return payment + laterPayments;
}

double calculateRepaymentWrapper(double loan, double interestRate, int years, double extraPayment) {
    double installment = 0.0;
    if (years > 0) installment = loan / (double)years; 
    return calculateRepayment(loan, interestRate, years, installment, extraPayment, 1);
}

int main() {
    double loan = 100000.0;
    double rate = 0.05;
    int years = 3;
    double extra = 0.0;

    printf("Repayment trace:\n");
    double totalPaid = calculateRepaymentWrapper(loan, rate, years, extra);
    printf("Total paid during %d years = %.2f\n", years, totalPaid);
    return 0;
}

