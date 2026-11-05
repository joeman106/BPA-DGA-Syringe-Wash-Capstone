import { componentTemplate } from "../data/componentTemplate";


//Add or update a component in the manifest state
export const addComponent = (newComponent, setManifest) => {
    setManifest(prev => [...prev, newComponent]);
};

export const updateComponent = (updatedComponent, setManifest) => {
    setManifest(prev =>
        prev.map(component =>
            component.id === updatedComponent.id
            ? updatedComponent
            : component
        )
    )
};

//Find a component given it's ID
export const getComponentById = (manifest, id) => {
    return manifest.find(component => component.id === id);
}

//Increment the quantity of a component given the component's ID and the current manifest
export const incrementComponentQuantity = (manifest, componentId) => {
    return manifest.map(component =>
        component.id === componentId
            ? { ...component, quantity: component.quantity + 1 }
            : component
    );
};