
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
using namespace std;

// Structure to store contributor details
struct Contributor
{
    string name;
    int age;
    double monthlyContribution;
    double expectedReturn;
};

// Pension Planner Class
class PensionPlanner
{
public:
    // Constants
    static constexpr int RETIREMENT_AGE = 60;
    static constexpr double MAX_RATE = 12.0;

    // Structure to store projection results
    struct Result
    {
        double totalCorpus;
        double employerCorpus;
        double totalContribution;
    };

    // Validate contributor details
    void validate(const Contributor& c)
    {
        if (c.age < 18 || c.age >= RETIREMENT_AGE)
            throw invalid_argument("Invalid age! Age must be 18 to 59.");

        if (c.monthlyContribution <= 0)
            throw invalid_argument("Monthly contribution must be positive.");

        if (c.expectedReturn < 0 ||
            c.expectedReturn > MAX_RATE)
            throw invalid_argument(
                "Expected return must be between 0 and 12%.");
    }

    // Common calculation function
    Result calculate(const Contributor& c,
                     double stepUpRate,
                     double matchRate)
    {
        validate(c);

        if (stepUpRate < 0 || stepUpRate > 20)
            throw invalid_argument("Invalid step-up rate.");

        if (matchRate < 0 || matchRate > 100)
            throw invalid_argument("Invalid employer match rate.");

        int years = RETIREMENT_AGE - c.age;

        double monthlyRate =
            c.expectedReturn / 100.0 / 12.0;

        double monthlyContribution =
            c.monthlyContribution;

        double corpus = 0;
        double employerCorpus = 0;
        double totalContribution = 0;

        cout << "\nYear-wise Projection Table\n";
        cout << "----------------------------------------------------------\n";

        cout << left
             << setw(8) << "Year"
             << setw(15) << "Age"
             << setw(18) << "Contribution"
             << setw(18) << "Corpus"
             << setw(18) << "Employer Share"
             << "\n";

        cout << "----------------------------------------------------------\n";

        for (int year = 1; year <= years; year++)
        {
            double yearlyContribution = 0;
            double yearlyEmployer = 0;

            // Monthly contribution calculation
            for (int month = 1; month <= 12; month++)
            {
                double employerContribution =
                    monthlyContribution * matchRate / 100.0;

                corpus = corpus * (1 + monthlyRate)
                         + monthlyContribution
                         + employerContribution;

                employerCorpus = employerCorpus *
                                (1 + monthlyRate)
                                + employerContribution;

                yearlyContribution += monthlyContribution;
                yearlyEmployer += employerContribution;
            }

            totalContribution += yearlyContribution;

            cout << left
                 << setw(8) << year
                 << setw(15) << (c.age + year)
                 << setw(18) << fixed << setprecision(2)
                 << yearlyContribution
                 << setw(18) << corpus
                 << setw(18) << employerCorpus
                 << "\n";

            // Annual contribution step-up
            monthlyContribution =
                monthlyContribution *
                (1 + stepUpRate / 100.0);
        }

        cout << "----------------------------------------------------------\n";

        Result result;
        result.totalCorpus = corpus;
        result.employerCorpus = employerCorpus;
        result.totalContribution = totalContribution;

        return result;
    }

    // Overloading 1: Fixed monthly contribution
    Result project(const Contributor& c)
    {
        cout << "\n=== FIXED CONTRIBUTION PROJECTION ===\n";

        return calculate(c, 0, 0);
    }

    // Overloading 2: Contribution with annual step-up
    Result project(const Contributor& c,
                   double stepUpRate)
    {
        cout << "\n=== STEP-UP CONTRIBUTION PROJECTION ===\n";

        return calculate(c, stepUpRate, 0);
    }

    // Overloading 3: Step-up with employer matching
    Result project(const Contributor& c,
                   double stepUpRate,
                   double matchRate)
    {
        cout << "\n=== STEP-UP + EMPLOYER MATCHING ===\n";

        return calculate(c, stepUpRate, matchRate);
    }

    // Display final results
    void displayResult(const Contributor& c,
                       const Result& r)
    {
        cout << "\nContributor: " << c.name << "\n";

        cout << "Projected Pension Corpus: Rs. "
             << fixed << setprecision(2)
             << r.totalCorpus << "\n";

        cout << "Employer Corpus Share: Rs. "
             << r.employerCorpus << "\n";

        cout << "Total Employee Contribution: Rs. "
             << r.totalContribution << "\n";
    }
};

// Main Function
int main()
{
    PensionPlanner planner;

    Contributor contributors[2];

    try
    {
        cout << "============================================\n";
        cout << "   PENSION FUND CONTRIBUTION PROJECTOR\n";
        cout << "============================================\n";

        // Input details of two contributors
        for (int i = 0; i < 2; i++)
        {
            cout << "\nEnter details of Contributor "
                 << i + 1 << ":\n";

            cout << "Name: ";
            cin >> contributors[i].name;

            cout << "Age: ";
            cin >> contributors[i].age;

            cout << "Monthly Contribution (Rs.): ";
            cin >> contributors[i].monthlyContribution;

            cout << "Expected Annual Return (%): ";
            cin >> contributors[i].expectedReturn;

            planner.validate(contributors[i]);
        }

        double stepUpRate;
        double matchRate;

        cout << "\nEnter Annual Step-Up Rate (%): ";
        cin >> stepUpRate;

        cout << "Enter Employer Matching Rate (%): ";
        cin >> matchRate;

        // Projection for both contributors
        for (int i = 0; i < 2; i++)
        {
            cout << "\n\n============================================\n";
            cout << "Contributor: "
                 << contributors[i].name << "\n";
            cout << "============================================\n";

            // 1. Fixed contribution
            PensionPlanner::Result r1 =
                planner.project(contributors[i]);

            planner.displayResult(contributors[i], r1);

            // 2. Annual step-up
            PensionPlanner::Result r2 =
                planner.project(contributors[i],
                               stepUpRate);

            planner.displayResult(contributors[i], r2);

            // 3. Step-up with employer matching
            PensionPlanner::Result r3 =
                planner.project(contributors[i],
                               stepUpRate,
                               matchRate);

            planner.displayResult(contributors[i], r3);
        }
    }
    catch (const exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    cout << "\nThank you for using Pension Fund Projector!\n";

    return 0;
}
