import '../App.css'
import '../styling/ComponentInputPage.css'
import '../styling/ManifestPage.css'
import { useState } from 'react';
import { useNavigate } from 'react-router';
import ManifestTable from '../components/ManifestTable';
import ComponentEditForm from '../components/ComponentEditForm';

function ManifestPage({ 
    manifest,
    onAdjustQuantity,
    onComponentUpdate
 }){

    const navigate = useNavigate();

    //State/handler for the edit component action button: finding the component to be edited
    //and setting the state to it's ID.
    const [editingComponentId, setEditingComponentId] = useState(null)
    const editingComponent = manifest.find(
        component => component.id === editingComponentId
    )

    const editingComponentHandler = (componentID) => {
        setEditingComponentId(componentID)
    }

    // Update the selected component w/user inputted changes and close the editing modal
    const saveHandler = async (updatedComponent) => {
        await onComponentUpdate(updatedComponent);
        setEditingComponentId(null);
    };

    return (
        <main className="manifest-page">
            <h1>Component Manifest</h1>
            <p>View/Update all components here!</p>

            <button
                type="button"
                className="return-button"
                onClick={() => navigate('/')}
            >
                Return to Dashboard
            </button>

            <div className="table-container">
                <ManifestTable
                    manifest = {manifest}
                    onAdjustQuantity={onAdjustQuantity}
                    onEdit = {editingComponentHandler}
                />

                <button
                    type="button"
                    className="manifest-input-button"
                    onClick={() => navigate('/add-component')}
                >
                    Add New Component
                </button>
            </div>

            {editingComponent && (
                <ComponentEditForm
                    key={editingComponent.id}
                    component={editingComponent}
                    onSave={saveHandler}
                    onCancel={() => setEditingComponentId(null)}
                />
            )}

        </main>
    );
}

export default ManifestPage