import '../App.css'
import '../styling/ComponentInputPage.css'
import { useState } from 'react';
import { useNavigate } from 'react-router';
import ManifestTable from '../components/ManifestTable';


function ManifestPage({ 
    manifest,
    onAdjustQuantity,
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
            
            <ManifestTable
            manifest = {manifest}
            onAdjustQuantity={onAdjustQuantity}
            onEdit = {editingComponentHandler}
            />
            
        </main>
    );
}

export default ManifestPage