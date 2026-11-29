import { useState, useEffect, useRef } from 'react'
import '../styling/ComponentInputForm.css'
import { componentTemplate } from '../data/componentTemplate.js'
import { categories } from '../data/categories.js'

function ComponentInputForm({onAddComponent}){
    //Initialize new component manifest entry state via useState and the component template
    //for initial values.
    const [isSaving, setIsSaving] = useState(false);
    const [saveError, setSaveError] = useState('');
    const savingRef = useRef(false);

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
    const handleSubmit = async (event) => {
        event.preventDefault();
        if (savingRef.current) return;
        setSaveError('');
        
        setNotification('');
        const name = manifestEntry.name.trim();
        const quantity = Number(manifestEntry.quantity);
        const price = Number(priceInputDollars);
        if (!name || !Number.isInteger(quantity) || quantity < 1 ||
            !priceInputDollars.trim() || !Number.isFinite(price) || price <= 0 ||
            !categories.some(cat => cat.id === manifestEntry.category) ||
            !['planned', 'purchased'].includes(manifestEntry.status)) {
            setSaveError('Enter valid component information and a price of at least $0.01.');
            return;
        }
        const componentPriceCents = Math.round(price * 100);
        const newComponent = {
            ...manifestEntry,
            id: crypto.randomUUID(),
            name,
            quantity,
            componentDocURL: (manifestEntry.componentDocURL ?? '').trim(),
            estUnitPriceCents: manifestEntry.status === 'planned' ? componentPriceCents : null,
            actUnitPriceCents: manifestEntry.status === 'purchased' ? componentPriceCents : null
        };

        savingRef.current = true;
        setIsSaving(true);
        try {
            const saved = await onAddComponent(newComponent);
            if (!saved?.id) throw new Error('Save confirmation was not received. Check the manifest before retrying.');
            setNotification(`${saved.name} added to manifest.`);
            setManifestEntry({ ...componentTemplate });
            setPriceInputDollars('');
        } catch (error) {
            setSaveError(error.message ?? 'Could not save component. Your input has been kept.');
        } finally {
            savingRef.current = false;
            setIsSaving(false);
        }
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
        <form className="component-input-form" onSubmit={handleSubmit} aria-busy={isSaving}>
            {saveError && <p role="alert">{saveError}</p>}

            {notification && (
                <div className="success-toast" role="status">
                    <span className="toast-icon">✓</span>

                    <div className="toast-content">
                        <strong>Component added!</strong>
                        <span>{notification}</span>
                    </div>

                    <button disabled={isSaving}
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
            <input disabled={isSaving}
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
                <select disabled={isSaving}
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
                <select disabled={isSaving}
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
                <input disabled={isSaving}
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

                <input disabled={isSaving}
                    id="component-price"
                    type="number"
                    min="0.01"
                    step="0.01"
                    value={priceInputDollars}
                    onChange={(e) => setPriceInputDollars(e.target.value)}
                    required
                />
            </div>

            <div className='form-field'>
                <label htmlFor='component-url'>URL/Link to Component Docs (If Available) </label>
                <input disabled={isSaving}
                    id="component-url"
                    name="componentDocURL"
                    type="text"
                    value={manifestEntry.componentDocURL}
                    onChange={entryChangeHandler}
                />
           </div>

           <div className = "form-actions">
                <button disabled={isSaving} type ="submit" className = "form-submit-button">
                    {isSaving ? 'Saving...' : 'Add Component'}
                </button>
           </div>
        </form>
    )
}

export default ComponentInputForm;