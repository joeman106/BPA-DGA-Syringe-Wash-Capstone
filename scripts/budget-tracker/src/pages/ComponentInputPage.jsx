
import '../App.css'
import '../styling/ComponentInputPage.css'
import ComponentInputForm from '../components/ComponentInputForm';
import { useNavigate } from 'react-router';

export default function ComponentInputPage({ onAddComponent }) {

    const navigate = useNavigate();

    return (
        <main className="component-input-page">
            <h1>Add Component</h1>

            <button
                type="button"
                className="return-button"
                onClick={() => navigate('/')}
            >
                Return to Dashboard
            </button>

            <ComponentInputForm
                onAddComponent={onAddComponent}
            />
        </main>
    );
}
