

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