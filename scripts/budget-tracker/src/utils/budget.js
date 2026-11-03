//Returns the remaining budget given the total budget and the component manifest in cents
export function getRemainingBudget(manifest, budgetTotal){
    return budgetTotal - (getPlannedTotal(manifest) + getActualTotal(manifest))
}

//Return the sum of planned/actual components using estimated or actual unit price and quantity
export function getPlannedTotal(manifest){
    const planned = getPlannedComponents(manifest)
    return planned.reduce((acc, obj) => 
        acc + (obj.estimatedUnitPriceCents * obj.quantity), 0)
}

export function getActualTotal(manifest){
    const actual = getActualComponents(manifest)
    return actual.reduce((acc, obj) =>
        acc + (obj.actualUnitPriceCents * obj.quantity), 0)
}

//Filter the manifest and return a list of only planned/actual components
export function getPlannedComponents(manifest){
    return manifest.filter(
        component =>
            component.status === "planned"
    )
}

export function getActualComponents(manifest){
    return manifest.filter(
        component =>
            component.status === "purchased"
    )
}

//Get a list of category-specific totals
export function getCategoryTotals(manifest){
    const actual = getActualComponents(manifest)
    const planned = getPlannedComponents(manifest)

    const actualCatTotals = actual.reduce((acc, obj) => {
        acc[obj.category] = (acc[obj.category] || 0) + 
        (obj.actualUnitPriceCents * obj.quantity)

        return acc
    }, {})

    const plannedCatTotals = planned.reduce((acc, obj) => {
        acc[obj.category] = (acc[obj.category] || 0) + 
        (obj.estimatedUnitPriceCents * obj.quantity)

        return acc
    }, {})

        return [...new Set([
        ...Object.keys(actualCatTotals),
        ...Object.keys(plannedCatTotals)
    ])].map(name => ({
        name,
        value: (actualCatTotals[name] ?? 0)
            + (plannedCatTotals[name] ?? 0)
    }));
}