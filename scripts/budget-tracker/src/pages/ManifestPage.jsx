import '../App.css'
import '../styling/ComponentInputPage.css'
import { useNavigate } from 'react-router';
import ManifestTable from '../components/ManifestTable';


function ManifestPage({ 
    manifest,
    onAdjustQuantity
 }){

    const navigate = useNavigate();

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
            />
        </main>
    );
}

export default ManifestPage