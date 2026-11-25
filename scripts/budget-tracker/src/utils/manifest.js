
//Add a new component to the manifest
export const addComponent = (manifest, newComponent) => {
    return [...manifest, newComponent];
};

//Update an existing component in the manifest
export const updateComponent = (manifest, updatedComponent) => {
    return manifest.map(component =>
        component.id === updatedComponent.id
            ? { ...component, ...updatedComponent }
            : component
    );
};

//Find a component given it's ID
export const getComponentById = (manifest, id) => {
    return manifest.find(component => component.id === id);
};

//Adjust the quantity of existing components
export const updateComponentQuantity = (manifest, componentId, amt) => {
    if (!Number.isInteger(amt)) return manifest;

    return manifest.map(component =>
        component.id === componentId
            ? {
                ...component,
                quantity: Math.max(1, component.quantity + amt)
            }
            : component
    );
};

//Remove a component from the manifest
export const removeComponent = (manifest, componentId) => {
    return manifest.filter(component =>
        component.id !== componentId
    );
};
