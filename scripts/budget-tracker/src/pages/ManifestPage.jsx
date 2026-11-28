import '../App.css'
import '../styling/ComponentInputPage.css'
import { useNavigate } from 'react-router';


export default function ManifestPage(){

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
        </main>
    );
}