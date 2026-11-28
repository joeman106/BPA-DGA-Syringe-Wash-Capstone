import '../App.css'
import '../styling/ComponentInputPage.css'
import ManifestRow from '../components/ManifestRow';
import { useNavigate } from 'react-router';


export default function ManifestPage({ manifest }){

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

            <table className="manifest-table">
                <thead>
                    <tr>
                        <th>Name</th>
                        <th>Category</th>
                        <th>Status</th>
                        <th>Quantity</th>
                        <th>Unit Price</th>
                        <th>Total Price</th>
                        <th>Docs</th>
                    </tr>
                </thead>

                <tbody>
                    {manifest.map(component => (
                        <ManifestRow
                            key={component.id}
                            component={component}
                        />
                    ))}
                </tbody>
            </table>
        </main>
    );
}