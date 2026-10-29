import '../styling/BudgetProgress.css'

//TODO: add legend explaining bar chart categories
function BudgetProgress({
    budgetTotal,
    budgetPurchased,
    budgetPlanned
}){

    const budgetProgress = {budgetTotal, budgetPurchased, budgetPlanned}

    //Define purchased/planned expense proportions to total budget, guard against dbz err
    const purchasedPercent = budgetTotal > 0 ? (budgetPurchased / budgetTotal) * 100 : 0
    const plannedPercent = budgetTotal > 0 ? (budgetPlanned / budgetTotal) * 100 : 0
    const remainingPercent = budgetTotal > 0 ? ((budgetPurchased + budgetPlanned) / budgetTotal) * 100 : 0
    return(
        <div className="budget-progress">
        <div
            className="progress-purchased"
            style={{ width: `${purchasedPercent}%` }}
        />

        <div
            className="progress-planned"
            style={{ width: `${plannedPercent}%` }}
        />

        <div
            className="progress-remaining"
            style={{ width: `${remainingPercent}%` }}
        />
        </div>
    )
}

export default BudgetProgress;