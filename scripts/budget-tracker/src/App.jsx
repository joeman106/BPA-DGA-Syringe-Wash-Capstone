import { useState } from 'react'
import { Routes, Route, useNavigate } from 'react-router';
import Dashboard from './pages/Dashboard.jsx'; 
import ComponentInputPage from './pages/ComponentInputPage.jsx';
import { initialManifest } from './data/initialManifest.js';
import { addComponent, updateComponent, updateComponentQuantity } from './utils/manifest.js';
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
    setManifest(prev => updateComponentQuantity(prev, componentID, qtyUpdateAmt));
  };

  console.log("Current Manifest:", manifest);

  return(
    <>
    <Routes>
    <Route
      path="/" 
      element={<Dashboard
                          manifest={manifest}
                          onAdjustQuantity={adjustQuantityHandler}
                        />}
    />

    <Route
      path="/add-component"
      element={<ComponentInputPage
                manifest={manifest}
                onAddComponent={addComponentHandler}
                onComponentUpdate ={updateComponentHandler}
                />}
      />
    </Routes>
    </>
  )

}

export default App
