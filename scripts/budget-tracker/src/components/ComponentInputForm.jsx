import { useState, useEffect } from 'react'
import '../styling/ComponentInputForm.css'
import { componentTemplate } from '../data/componentTemplate.js'
import { categories } from '../data/categories.js'

function ComponentInputForm({onAddComponent}){
    //Initialize new component manifest entry state via useState and the component template
    //for initial values.
    const [manifestEntry, setManifestEntry] = useState(
        () => ({ ...componentTemplate})
    )

    //State to store the user input of the price as it is inputted in dollars but operations are
    //done in cents
    const [priceInputDollars, setPriceInputDollars] = useState("")

    //Popup/notifications indicating successful/failed component additions on form submission
    const [notification, setNotification] = useState("")
    //Default time notification appears on screen before disappearing
    const notiTimeoutMs = 3000

    //Generic entry change handler, when new input of any type (categorical, numeric, text)
    //is inputted, the handler is called with the name, value, and type of value and uses the
    //manifest entry set state value to modify it
    const entryChangeHandler = (entry) => {
        const { name, value, type } = entry.target;
        setManifestEntry(prev => ({
            ...prev,
            [name]: type === "number"
            ? (value === ""?"": Number(value))
            : value
        }));
    };

    //Add entry to the manifest using the onAdd handler from App, update unit price to cents,
    //create a unique ID for the component using the randomUUID function
    const handleSubmit = (event) => {
        event.preventDefault();
        
        const componentPriceCents = Math.round(Number(priceInputDollars * 100));

        const newComponent = {
            ...manifestEntry,
            id: crypto.randomUUID(),
            name: manifestEntry.name.trim(), 
            estUnitPriceCents: 
                manifestEntry.status === "planned" ? componentPriceCents : 0,
            actUnitPriceCents:
                manifestEntry.status === "purchased" ? componentPriceCents : 0
        };

        onAddComponent(newComponent)

        //Indicate component added to manifest
        setNotification(
            `${newComponent.name} added to manifest.`
        );
        
        setManifestEntry({...componentTemplate});
        setPriceInputDollars("");
    };

    //Clear notification after set ms
    useEffect(() => {
        if (!notification) return;

        const timer = setTimeout(() => {
            setNotification("");
        }, notiTimeoutMs);

        return () => clearTimeout(timer);
    }, [notification]);

    return(
        <form className="component-input-form" onSubmit={handleSubmit}>

            {notification && (
                <div className="success-toast" role="status">
                    <span className="toast-icon">✓</span>

                    <div className="toast-content">
                        <strong>Component added!</strong>
                        <span>{notification}</span>
                    </div>

                    <button
                        type="button"
                        className="toast-close"
                        aria-label="Dismiss notification"
                        onClick={() => setNotification("")}
                    >
                        ×
                    </button>
                </div>
            )}


           <div className='form-field'>
            <label htmlFor='component-name'>Component Name </label>
            <input
                id="component-name"
                name="name"
                type="text"
                placeholder="e.g Solenoid Valve"
                value={manifestEntry.name}
                onChange={entryChangeHandler}
                required
                />
           </div>

           <div className='form-field'>
                <label htmlFor='component-status'>Planned or Actual Purchase? </label>
                <select
                    id="component-status" 
                    name="status"
                    value={manifestEntry.status}
                    onChange={entryChangeHandler}
                    required
                >
                    <option value="planned">Planned Purchase</option>
                    <option value="purchased">Actual Purchase</option>
                </select>
           </div>

           <div className='form-field'>
                <label htmlFor='component-category'>Component Category? </label>
                <select
                    id="component-category"
                    name="category"
                    value={manifestEntry.category}
                    onChange={entryChangeHandler}
                    required
                >
                    <option value="" disabled>Select a category</option>
                    {categories.map(category => (
                        <option key={category.id} value={category.id}>
                            {category.label}
                        </option>
                    ))}
                </select>
           </div>

            <div className='form-field'>
                <label htmlFor='component-quantity'>Planned/Actual Purchase Quantity </label>
                <input
                    id="component-quantity"
                    name="quantity"
                    type="number"
                    min="1"
                    step="1"
                    value={manifestEntry.quantity}
                    onChange={entryChangeHandler}
                    required
                />
           </div>

            <div className="form-field">
                <label htmlFor="component-price">
                    {manifestEntry.status === "planned"
                        ? "Estimated Unit Price ($)"
                        : "Actual Unit Price ($)"}
                </label>

                <input
                    id="component-price"
                    type="number"
                    min="0"
                    step="0.01"
                    value={priceInputDollars}
                    onChange={(e) => setPriceInputDollars(e.target.value)}
                    required
                />
            </div>

            <div className='form-field'>
                <label htmlFor='component-url'>URL/Link to Component Docs (If Available) </label>
                <input
                    id="component-url"
                    name="componentDocURL"
                    type="text"
                    value={manifestEntry.componentDocURL}
                    onChange={entryChangeHandler}
                />
           </div>

           <div className = "form-actions">
                <button type ="submit" className = "form-submit-button">
                    Add Component
                </button>
           </div>
        </form>
    )
}

export default ComponentInputForm;