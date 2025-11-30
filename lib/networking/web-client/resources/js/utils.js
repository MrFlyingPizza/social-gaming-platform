/**
 * utils.js
 * Utility functions for UI manipulation and state management
 */

import { CSS_CLASSES, DISPLAY, MESSAGES } from './constants.js';

/**
 * Sets status message with appropriate styling
 * @param {HTMLElement} element - The status element
 * @param {string} message - The message to display
 * @param {string} type - 'error', 'success', or '' for neutral
 */
export function setStatus(element, message, type = '') {
    element.textContent = message;
    element.className = type
        ? `${CSS_CLASSES.STATUS_MESSAGE} ${type}`
        : CSS_CLASSES.STATUS_MESSAGE;
}

/**
 * Clears status message
 * @param {HTMLElement} element - The status element
 */
export function clearStatus(element) {
    element.textContent = '';
}

/**
 * Shows or hides an element
 * @param {HTMLElement} element - The element to show/hide
 * @param {boolean} show - True to show, false to hide
 */
export function toggleDisplay(element, show) {
    element.style.display = show ? DISPLAY.BLOCK : DISPLAY.NONE;
}

/**
 * Creates and displays a message in the messages container
 * @param {HTMLElement} messagesContainer - The container element
 * @param {string} messageText - The message text to display
 */
export function displayMessage(messagesContainer, messageText) {
    const messageDiv = document.createElement('div');
    messageDiv.className = CSS_CLASSES.MESSAGE;
    messageDiv.textContent = messageText;
    messagesContainer.appendChild(messageDiv);

    // Make sure messages container is visible
    toggleDisplay(messagesContainer, true);

    // Auto-scroll to bottom
    messagesContainer.scrollTop = messagesContainer.scrollHeight;
}

/**
 * Handles WebSocket close event
 * @param {CloseEvent} event - The close event
 * @param {Function} resetCallback - Callback to reset state
 */
export function handleWebSocketClose(event, resetCallback) {
    console.log('WebSocket connection closed');
    console.log('Close code:', event.code, 'Reason:', event.reason);

    // Show dialog with close reason
    let message = MESSAGES.CONNECTION_CLOSED;
    if (event.reason) {
        message += `: ${event.reason}`;
    }
    alert(message);

    // Reset to initial state
    resetCallback();
}

/**
 * Transitions to active connection UI (after create or join)
 * @param {Object} elements - Object containing UI elements
 * @param {string} successMessage - Message to display on success
 * @param {WebSocket} ws - WebSocket connection
 * @param {Function} closeHandler - Handler for WebSocket close events
 */
export function transitionToActiveConnection(elements, successMessage, ws, closeHandler) {
    const {
        createGamePanel,
        joinGamePanel,
        connectionControls,
        messagesContainer,
        messageInput
    } = elements;

    // Hide panels
    toggleDisplay(createGamePanel, false);
    toggleDisplay(joinGamePanel, false);

    // Show active connection UI
    toggleDisplay(connectionControls, true);
    toggleDisplay(messagesContainer, true);
    messagesContainer.innerHTML = '';

    displayMessage(messagesContainer, successMessage);

    // Clear and focus input
    messageInput.value = '';
    messageInput.focus();

    // Update close handler for active connection
    ws.onclose = closeHandler;
}
