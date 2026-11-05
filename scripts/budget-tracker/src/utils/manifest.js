import { componentTemplate } from "../data/componentTemplate";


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

export const getComponentById = (manifest, id) => {
    return manifest.find(component => component.id === id);
}

export const incrementComponentQuantity = (manifest, componentId) => {
    return manifest.map(component =>
        component.id === componentId
            ? { ...component, quantity: component.quantity + 1 }
            : component
    );
};