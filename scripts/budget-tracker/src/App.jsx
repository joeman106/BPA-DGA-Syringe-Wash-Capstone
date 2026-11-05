import { Routes, Route, useNavigate } from 'react-router';
import Dashboard from './pages/Dashboard.jsx'; 
import ComponentInputPage from './pages/ComponentInputPage.jsx';
import { addComponent, updateComponent, getComponentById, updateComponentQuantity } from './utils/manifest.js';
import './App.css'

function App() {

  const[manifest, setManifest] = useState(initialManifest);

  const addComponentHandler = (newComponent) => {
    setManifest(prev => addComponent(prev, newComponent));
  };

  const updateComponentHandler = (updatedComponent) => {
    setManifest(prev => updateComponent(prev, updatedComponent));
  };

  const adjustQuantityHandler = (componentID, qtyUpdateAmt) => {
    setManifest(prev => adjustQuantityHandler(prev, componentID, qtyUpdateAmt));
  };

  return(
    <>
    <Routes>
    <Route
      path="/" element={<Dashboard/>}
    />

    <Route
      path="/add-component"
      element={<ComponentInputPage/>}
      />
    </Routes>
    </>
  )
}


export default App
